"""Export Wii RetroAchievements library to a local SD/USB cache (PC only)."""
import argparse
import csv
import getpass
import json
import os
import re
import struct
import time
import urllib.error
import urllib.parse
import urllib.request
from pathlib import Path
from io import BytesIO

BASE="https://retroachievements.org/API/"
MEDIA="https://media.retroachievements.org"
WII=19

def clean(s):
    return " ".join(str(s or "").encode("ascii","replace").decode("ascii").replace("\t"," ").replace("\n"," ").replace("\r"," ").split())

def save(path,rows):
    path.parent.mkdir(parents=True,exist_ok=True)
    p=path.with_suffix(".pending")
    with p.open("w",newline="",encoding="ascii") as f:
        csv.writer(f,delimiter="\t",lineterminator="\n").writerows(rows)
    p.replace(path)

def api(endpoint,params,key):
    assert endpoint in ("API_GetUserCompletionProgress","API_GetGameInfoAndUserProgress")
    url=BASE+endpoint+".php?"+urllib.parse.urlencode({"y":key,**params})
    req=urllib.request.Request(url,headers={"User-Agent":"WiiRA-Library/0.2"})
    try:
        with urllib.request.urlopen(req,timeout=25) as response:
            return json.load(response)
    except (urllib.error.HTTPError,urllib.error.URLError) as exc:
        raise RuntimeError(f"{endpoint} failed ({type(exc).__name__})") from None

def fetch(user,key,details=True,delay=.5,getter=api):
    games=[];offset=0
    while True:
        page=getter("API_GetUserCompletionProgress",{"u":user,"c":500,"o":offset},key)
        items=page.get("Results") or []
        if not isinstance(items,list):raise RuntimeError("Invalid Results")
        games += [x for x in items if int(x.get("ConsoleID") or 0)==WII]
        offset+=len(items)
        if not items or offset>=int(page.get("Total") or 0):break
        time.sleep(delay)
    details_out={}
    if details:
        for i,g in enumerate(games):
            d=getter("API_GetGameInfoAndUserProgress",{"u":user,"g":int(g["GameID"])},key)
            if d and int(d.get("ID") or 0)==int(g["GameID"]):details_out[int(g["GameID"])]=d
            if i+1<len(games):time.sleep(delay)
    return games,details_out

def game_row(g):
    return [int(g["GameID"]),clean(g.get("Title")),int(g.get("NumAwarded") or 0),
            int(g.get("NumAwardedHardcore") or 0),int(g.get("MaxPossible") or 0)]

def achievement_rows(detail):
    for a in (detail.get("Achievements") or {}).values():
        if not isinstance(a,dict):continue
        yield [int(a["ID"]),int(detail["ID"]),clean(a.get("Title")),
               clean(a.get("Description")),int(a.get("Points") or 0),
               int(bool(a.get("DateEarned") or a.get("DateEarnedHardcore"))),
               int(bool(a.get("DateEarnedHardcore")))]

def validated(path):
    return path if isinstance(path,str) and re.fullmatch(r"/(?:Images|Badge)/[A-Za-z0-9_-]+\.png",path) else None

def image_fetch(path):
    if not validated(path):return None
    req=urllib.request.Request(MEDIA+path,headers={"User-Agent":"WiiRA-Library/0.2"})
    try:
        with urllib.request.urlopen(req,timeout=20) as resp:
            if urllib.parse.urlparse(resp.geturl()).hostname != "media.retroachievements.org":return None
            raw=resp.read(2000001)
            return raw if len(raw)<=2000000 else None
    except (urllib.error.HTTPError,urllib.error.URLError,OSError):return None

def rgb565(raw,size):
    from PIL import Image
    with Image.open(BytesIO(raw)) as original:
        if original.width>2048 or original.height>2048:raise ValueError("Image too big")
        img=original.convert("RGBA")
    img.thumbnail((size,size),Image.Resampling.LANCZOS)
    canvas=Image.new("RGBA",(size,size),(33,33,33,255))
    canvas.alpha_composite(img,((size-img.width)//2,(size-img.height)//2))
    out=bytearray(size*size*2)
    for i,(r,g,b) in enumerate(canvas.convert("RGB").getdata()):
        struct.pack_into(">H",out,2*i,((r>>3)<<11)|((g>>2)<<5)|(b>>3))
    return bytes(out)

def artwork(games,details,folder,maximum):
    jobs=[]
    for game in games:
        gid=int(game["GameID"]);d=details.get(gid) or {}
        cover=validated(d.get("ImageBoxArt") or game.get("ImageIcon"))
        if cover:jobs.append((f"cover_{gid}.rgb565",cover,64))
        for a in (d.get("Achievements") or {}).values():
            badge=str(a.get("BadgeName") or "")
            if re.fullmatch(r"[A-Za-z0-9_-]{1,64}",badge):
                jobs.append((f"badge_{int(a['ID'])}.rgb565",f"/Badge/{badge}.png",40))
    folder.mkdir(parents=True,exist_ok=True)
    count=0
    for name,url,size in jobs[:maximum]:
        dest=folder/name
        if dest.exists() and dest.stat().st_size==2*size*size:
            count+=1;continue
        data=image_fetch(url)
        if data:
            try:
                dest.write_bytes(rgb565(data,size));count+=1
            except (ValueError,OSError):pass
        time.sleep(.2)
    return count

def main(argv=None):
    p=argparse.ArgumentParser(description="Export Wii RetroAchievements games and artwork")
    p.add_argument("--user",required=True,help="RetroAchievements username or ULID")
    p.add_argument("--out",type=Path,default=Path("ra-home-export"))
    p.add_argument("--skip-details",action="store_true")
    p.add_argument("--artwork",action="store_true")
    p.add_argument("--max-artwork",type=int,default=400)
    p.add_argument("--delay",type=float,default=.5)
    args=p.parse_args(argv)
    if args.delay<.4 or not 0<=args.max_artwork<=4000:
        p.error("Delay or max-artwork invalid")
    key=os.getenv("RA_WEB_API_KEY") or getpass.getpass("RetroAchievements Web API key (not saved): ")
    if not key.strip():p.error("API key required")
    try:
        games,details=fetch(args.user,key,not args.skip_details,args.delay)
        g_rows=[game_row(g) for g in games]
        a_rows=[r for d in details.values() for r in achievement_rows(d)]
        save(args.out/"games.tsv",[["ACCOUNT",clean(args.user)]]+g_rows)
        save(args.out/"achievements.tsv",a_rows)
        count=artwork(games,details,args.out/"assets",args.max_artwork) if args.artwork else 0
    except (RuntimeError,OSError) as e:
        print(f"Export failed: {e}",file=sys.stderr);return 1
    print(f"Exported {len(g_rows)} Wii games, {len(a_rows)} achievements, {count} images.")
    print("Copy to sd:/apps/ra-home/ or usb:/apps/ra-home/")
    return 0

if __name__=="__main__":
    import sys
    sys.exit(main())
