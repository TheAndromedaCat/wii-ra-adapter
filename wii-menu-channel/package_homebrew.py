"""Package the native Wii Library for Homebrew Channel, without installing a WAD."""
import shutil
import sys
import zipfile
from pathlib import Path
from xml.sax.saxutils import escape

ROOT=Path(__file__).resolve().parent
OUT=ROOT/"out"
APP="apps/ra-home/"
DOL=ROOT/"ra-home.dol"
ICON=ROOT/"assets/hbc_icon_128x48.png"
META="""<?xml version="1.0" encoding="UTF-8"?>
<app version="1">
 <name>RetroAchievements Wii Library</name>
 <coder>TheAndromedaCat / Wii RA contributors</coder>
 <version>0.1.0-dev</version>
 <release_date>20261216000000</release_date>
 <short_description>Browse your Wii RetroAchievements library</short_description>
 <long_description>Browse Wii games, achievements and offline account progress.
Requires an exported SD/USB account cache. No System Menu or IOS patching.
This is experimental homebrew, not an official RetroAchievements channel.</long_description>
</app>
"""
INSTRUCTIONS="""RetroAchievements Wii Library (development Homebrew Channel build)

Copy the apps/ra-home directory to the root of your SD or USB device.
Launch via Homebrew Channel, NOT an installable WAD.

For account data, put games.tsv, achievements.tsv, and optionally assets/
inside apps/ra-home on the same device. To generate these on a PC:
    py -3 export_ra_library.py --user YOUR_RA_USERNAME --artwork
Only the PC uses your RetroAchievements Web API key. The key should never
be copied to Wii storage or placed in a public repository.

Demo data is automatically shown when no account cache is available.
No real game launch, built-in System Menu channel, or in-game HOME overlay
is included in this standalone release.
"""

def main():
    if not DOL.is_file():
        raise SystemExit("Build ra-home.dol before packaging.")
    if not ICON.is_file():
        raise SystemExit("Run create_channel_art.py before packaging.")
    if DOL.stat().st_size>10_000_000:
        raise SystemExit("Unexpectedly large DOL; not packaging.")
    OUT.mkdir(parents=True,exist_ok=True)
    archive=OUT/"RetroAchievements-Wii-HBC-dev.zip"
    with zipfile.ZipFile(archive,"w",compression=zipfile.ZIP_DEFLATED) as z:
        z.write(DOL,APP+"boot.dol")
        z.write(ICON,APP+"icon.png")
        z.writestr(APP+"meta.xml",META)
        z.writestr("README-FIRST.txt",INSTRUCTIONS)
    with zipfile.ZipFile(archive) as z:
        if z.testzip() is not None:
            raise SystemExit("Package failed verification")
        assert set(z.namelist())=={
            APP+"boot.dol",APP+"icon.png",APP+"meta.xml","README-FIRST.txt"}
    print(f"Created {archive} ({archive.stat().st_size} bytes).")
    print("This is an HBC application archive, not an installable Wii channel WAD.")

if __name__=="__main__":
    sys.exit(main())
