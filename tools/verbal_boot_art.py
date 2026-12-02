#!/usr/bin/env python3
"""Generate original fork art; do not redistribute Melodee's reserved boot artwork."""
from pathlib import Path
import importlib.util
from PIL import Image,ImageDraw,ImageFont
r=Path(__file__).resolve().parents[1]
spec=importlib.util.spec_from_file_location('boot_art',r/'tools/boot_art.py');m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
folder=r/'build/verbal-art';folder.mkdir(parents=True,exist_ok=True)
fontpath=next((r/'build/deps/fonts/spacegrotesk').rglob('*.ttf'))
logo=Image.new('RGBA',(320,240));d=ImageDraw.Draw(logo)
font=ImageFont.truetype(str(fontpath),42);small=ImageFont.truetype(str(fontpath),12)
d.text((160,105),'VERBAL',font=font,fill='#dce6e3',anchor='mm')
d.text((160,142),'VOICE TO PATTERN',font=small,fill='#62d9a8',anchor='mm')
back=Image.new('RGB',(320,240),'#171c23');d=ImageDraw.Draw(back)
for y in range(0,240,4):d.line((0,y,320,y),fill='#1a2028')
for x in range(16,320,24):d.line((x,186,x+7,186),fill='#345f52',width=2)
for name,im in [('logo',logo),('backdrop',back)]:im.save(folder/f'{name}.png')
header='// SPDX-License-Identifier: MIT\n// Copyright (C) 2026 Paul Weigl\n// Original Verbal fork artwork; not the upstream reserved Melodee artwork.\n'
m.write('boot_logo.cpp',header,m.literal('boot_logo_png',m.image_chunks(folder/'logo.png'),'Verbal logo'))
m.write('boot_backdrop.cpp',header,m.literal('boot_backdrop_png',m.image_chunks(folder/'backdrop.png'),'Verbal backdrop'))
