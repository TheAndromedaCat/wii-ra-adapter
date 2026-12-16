import importlib.util
import tempfile
import unittest
import unittest.mock
from pathlib import Path

SPEC=importlib.util.spec_from_file_location(
    "exporter",Path(__file__).resolve().parents[1]/"export_ra_library.py")
mod=importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(mod)

class Exporter(unittest.TestCase):
    def test_filter_pagination_and_awards(self):
        queries=[]
        def fake(endpoint,params,key):
            self.assertEqual(key,"TEST_KEY")
            queries.append((endpoint,dict(params)))
            if endpoint.endswith("CompletionProgress"):
                if params["o"]==0:
                    return {"Total":3,"Results":[
                        {"GameID":123,"ConsoleID":19,"Title":"Demo Wii","NumAwarded":2,
                         "NumAwardedHardcore":1,"MaxPossible":4,"ImageIcon":"/Images/000123.png"},
                        {"GameID":555,"ConsoleID":1,"Title":"Not Wii"},
                    ]}
                return {"Total":3,"Results":[{"GameID":124,"ConsoleID":19,
                    "Title":"Second Wii","NumAwarded":0,"MaxPossible":2}]}
            return {"ID":params["g"],"Achievements":{
                "1":{"ID":1001,"Title":"Progress","Description":"Test unlock","Points":5,
                     "DateEarned":"2026-12-16","DateEarnedHardcore":None,"BadgeName":"123456"},
                "2":{"ID":1002,"Title":"Hardcore","Description":"Done","Points":10,
                     "DateEarnedHardcore":"2026-12-16","BadgeName":"123457"}}}
        with unittest.mock.patch.object(mod.time,"sleep"):
            games,details=mod.fetch("Example","TEST_KEY",True,.5,fake)
        self.assertEqual([g["GameID"] for g in games],[123,124])
        self.assertEqual(len(details),2)
        self.assertEqual(mod.game_row(games[0]),[123,"Demo Wii",2,1,4])
        entries=list(mod.achievement_rows(details[123]))
        self.assertEqual(entries[0][-2:],[1,0])
        self.assertEqual(entries[1][-2:],[1,1])
        self.assertEqual(queries[1][1]["o"],2)

    def test_sanitize_and_media_allowlist(self):
        self.assertEqual(mod.clean("Tabbed\tName\n"),"Tabbed Name")
        self.assertEqual(mod.validated("/Images/123.png"),"/Images/123.png")
        self.assertEqual(mod.validated("/Badge/123_4.png"),"/Badge/123_4.png")
        for url in ["https://host/secret.png","/Images/../secret.png","/Images/a.svg"]:
            self.assertIsNone(mod.validated(url))

    def test_rgb565(self):
        from PIL import Image
        from io import BytesIO
        image=Image.new("RGB",(1,1),(255,0,0))
        buf=BytesIO()
        image.save(buf,format="PNG")
        data=mod.rgb565(buf.getvalue(),2)
        self.assertEqual(len(data),8)
        self.assertEqual(data[0:2],b"\xf8\x00")

    def test_tsv_format(self):
        with tempfile.TemporaryDirectory() as folder:
            file=Path(folder)/"games.tsv"
            mod.save(file,[["ACCOUNT","Fixture"],[123,"Demo Wii",2,1,4]])
            self.assertEqual(file.read_text(), "ACCOUNT\tFixture\n123\tDemo Wii\t2\t1\t4\n")

if __name__=="__main__":
    unittest.main()
