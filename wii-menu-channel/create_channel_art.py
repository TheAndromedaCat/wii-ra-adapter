from PIL import Image, ImageDraw, ImageFont
from pathlib import Path
root=Path(r"E:\Projects\wii-ra-adapter\wii-menu-channel")
out=root/"assets";out.mkdir(parents=True,exist_ok=True)
logo=Image.open(str(Path.home() / "Downloads" / "RetroAchievements_logo_square_color.png")).convert("RGBA")
bg=(22,22,22,255);panel=(26,26,26,255);line=(33,33,33,255)
text=(215,215,215,255);sub=(160,160,160,255)
blue=(44,151,250,255);gold=(204,153,0,255)
font_regular=r"C:\Windows\Fonts\verdana.ttf";font_bold=r"C:\Windows\Fonts\verdanab.ttf"
def resized(w,h):
    img=logo.copy();img.thumbnail((w,h),Image.Resampling.LANCZOS);return img
def centered(draw,string,font,y,color,w):
    box=draw.textbbox((0,0),string,font=font)
    draw.text(((w-box[2]+box[0])//2,y),string,font=font,fill=color)
for w,h in [(128,96),(170,96)]:
    image=Image.new("RGBA",(w,h),bg);d=ImageDraw.Draw(image)
    d.rectangle((1,1,w-2,h-2),outline=line)
    mark=resized(int(w*.76),int(h*.53))
    image.alpha_composite(mark,((w-mark.width)//2,4))
    font=ImageFont.truetype(font_bold,14 if w==170 else 11)
    while d.textbbox((0,0),"RetroAchievements",font=font)[2]>w-10:
        font=ImageFont.truetype(font_bold,font.size-1)
    centered(d,"RetroAchievements",font,int(h*.68),text,w)
    d.line((int(w*.28),h-11,int(w*.72),h-11),fill=gold,width=2)
    image.save(out/("channel_icon_%dx%d.png"%(w,h)),optimize=True)
for filename,w,h in [("selected_banner_608x456.png",608,456),("selected_banner_wide_836x456.png",836,456)]:
    image=Image.new("RGBA",(w,h),panel);d=ImageDraw.Draw(image)
    d.rectangle((12,12,w-13,h-13),fill=bg,outline=line,width=2)
    d.line((24,26,w-24,26),fill=blue,width=2)
    mark=resized(int(w*.57),int(h*.48))
    image.alpha_composite(mark,((w-mark.width)//2,72))
    centered(d,"RetroAchievements",ImageFont.truetype(font_bold,33 if w==608 else 40),288,text,w)
    centered(d,"Wii Library",ImageFont.truetype(font_regular,18),346,sub,w)
    d.line((w//2-42,398,w//2+42,398),fill=gold,width=3)
    image.save(out/filename,optimize=True)
# Homebrew Channel icon is 128x48, distinct from Wii Menu channel art.
hbc=Image.new("RGBA",(128,48),bg)
d=ImageDraw.Draw(hbc)
d.rectangle((0,0,127,47),outline=line)
mark=resized(43,42)
hbc.alpha_composite(mark,(4,(48-mark.height)//2))
font=ImageFont.truetype(font_bold,10)
while d.textbbox((0,0),"RetroAchievements",font=font)[2]>78:
    font=ImageFont.truetype(font_bold,font.size-1)
d.text((47,10),"RetroAchievements",font=font,fill=text)
d.text((47,27),"Wii Library",font=ImageFont.truetype(font_regular,9),fill=sub)
hbc.save(out/"hbc_icon_128x48.png",optimize=True)
(out/"README.md").write_text("""# RetroAchievements Wii channel artwork
These images are raster compositions of the original current RA logo at
C:\\Users\\Andromeda\\Downloads\\RetroAchievements_logo_square_color.png
and Verdana typography from the site's CSS. No image synthesis.
Backgrounds: #161616, #1a1a1a, #212121; highlights #2c97fa/#cc9900.
- channel_icon_128x96.png: Wii channel icon artwork.
- channel_icon_170x96.png: layout foreground.
- selected_banner_608x456.png: 4:3 selected-channel art.
- selected_banner_wide_836x456.png: 16:9 design reference.

Not an installable WAD! A Wii channel requires correct TPL/BRLYT/BRLAN,
icon.bin, banner.bin and IMET metadata. Test on isolated Dolphin NAND
before physical console installation.
""",encoding="utf-8")
for p in sorted(out.iterdir()):print(p.name,p.stat().st_size)
