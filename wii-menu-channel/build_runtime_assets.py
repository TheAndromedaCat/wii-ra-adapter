from PIL import Image, ImageDraw, ImageFont
from pathlib import Path
base=Path(r"E:\Projects\wii-ra-adapter\wii-menu-channel")
assets=base/"assets";assets.mkdir(exist_ok=True)
logo=Image.open(str(Path.home() / "Downloads" / "RetroAchievements_logo_square_color.png")).convert("RGBA")
logo.thumbnail((160,88),Image.Resampling.LANCZOS)
# Bilinear-ready RGBA; transparent edge preserved
lw=(logo.width+3)//4*4;lh=(logo.height+3)//4*4
padded=Image.new("RGBA",(lw,lh));padded.alpha_composite(logo,((lw-logo.width)//2,(lh-logo.height)//2))
(assets/"logo_runtime.rgba").write_bytes(padded.tobytes())
(fontregular,fontbold)=(r"C:\Windows\Fonts\verdana.ttf",r"C:\Windows\Fonts\verdanab.ttf")
# Two fixed glyph bitmaps; 24x30 px cells x 95 ascii characters, 12px regular + 18px bold
WIDTH=24;HEIGHT=30
glyphs=bytearray();adv=[]
for filename,size in [(fontregular,14),(fontbold,18)]:
 font=ImageFont.truetype(filename,size)
 for code in range(32,127):
  char=chr(code);im=Image.new("L",(WIDTH,HEIGHT));d=ImageDraw.Draw(im)
  d.text((0,0),char,font=font,fill=255,stroke_width=0)
  glyphs.extend(im.tobytes());adv.append(max(1,min(24,int(font.getlength(char)+.6))))
(assets/"verdana_bitmap.bin").write_bytes(glyphs)
h=base/"source"/"render_assets.h"
h.write_text("#ifndef RA_RENDER_ASSETS_H\n#define RA_RENDER_ASSETS_H\n"
 +f"#define RA_LOGO_W {lw}\n#define RA_LOGO_H {lh}\n#define RA_GLYPH_W {WIDTH}\n#define RA_GLYPH_H {HEIGHT}\n"
 +"extern const unsigned char ra_logo_bytes[];\nextern const unsigned char ra_font_bytes[];\n"
 +"static const unsigned char ra_glyph_adv[190]={"+",".join(map(str,adv))+"};\n#endif\n",encoding="utf-8")
asm=base/"source"/"embedded_assets.S"
asm.write_text('.section .rodata\n.balign 32\n.global ra_logo_bytes\nra_logo_bytes:\n.incbin "../assets/logo_runtime.rgba"\n.balign 32\n.global ra_font_bytes\nra_font_bytes:\n.incbin "../assets/verdana_bitmap.bin"\n',encoding="utf-8")
print("logo",padded.size,"bytes",len(padded.tobytes()),"font bytes",len(glyphs))
