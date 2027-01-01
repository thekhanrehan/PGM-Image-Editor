# PGM Image Editor (C++)

A menu-driven console editor for plain (P2) PGM images: point operations, rotation, flipping,
cropping, resizing, spatial filters, joining and blending two images, and simple similarity checks.

## Run it
```
g++ -std=c++17 image_editor.cpp -o image_editor
./image_editor
```
Run it from this folder so it can find `Data.txt` (the menu). Put your `.pgm` images here too.
"View image" uses IrfanView on Windows.
