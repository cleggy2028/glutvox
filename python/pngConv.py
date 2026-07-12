from PIL import Image
import numpy as np

print("#include <stdint.h>\n")
im = Image.open("heightmap.png")
col,row =  im.size
#data = np.zeros((row*col, 5))
pixels = im.load()
print("const terrColumn hmap[1024][1024] = {", end="")
for i in range(row):
    print(" {",end="")
    for j in range(col):
        val =  pixels[i,j]
        print("{0,",end="")
        print(val, end="}, ")
    print("},",end="")
print("};\n\n")

img = Image.open("colourmap.png")
col,row =  img.size
#data = np.zeros((row*col, 5))
pixels = img.load()
img_rgb = img.convert ("RGB")
print("const uint8_t cmap_r[1024][1024] = {", end="")
for i in range(row):
    print(" {",end="")
    for j in range(col):
        valtup = img_rgb.getpixel((i,j))
        val = valtup[0]
        print(val,end=", ")
    print("},",end="")
print("};",end="\n\n")


print("const uint8_t cmap_g[1024][1024] = {", end="")
for i in range(row):
    print(" {",end="")
    for j in range(col):
        valtup = img_rgb.getpixel((i,j))
        val = valtup[1]
        print(val,end=", ")
    print("},",end="")
print("};",end="\n\n")

print("const uint8_t cmap_b[1024][1024] = {", end="")
for i in range(row):
    print(" {",end="")
    for j in range(col):
        valtup = img_rgb.getpixel((i,j))
        val = valtup[2]
        print(val,end=", ")
    print("},",end="")
print("};",end="")
