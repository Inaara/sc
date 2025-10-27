from PIL import Image, ImageDraw
import random

def create_pony_texture():
    img = Image.new('RGB', (512, 512), '#FFB6C1')
    draw = ImageDraw.Draw(img)
    colors = ['#FF69B4', '#FFD700', '#FF1493', '#DA70D6', '#FFC0CB']
    for _ in range(50):
        x, y = random.randint(0, 512), random.randint(0, 512)
        r = random.randint(15, 40)
        draw.ellipse([x-r, y-r, x+r, y+r], fill=random.choice(colors))
    img.save('resources/texture1.bmp')
    print("✓ texture1.bmp (ponies)")

def create_kitten_texture():
    img = Image.new('RGB', (512, 512), '#FFE4B5')
    draw = ImageDraw.Draw(img)
    for i in range(0, 512, 50):
        color = '#FF8C00' if i % 100 == 0 else '#FFA500'
        draw.rectangle([i, 0, i+30, 512], fill=color)
    for _ in range(30):
        x, y = random.randint(30, 482), random.randint(30, 482)
        draw.ellipse([x, y, x+12, y+12], fill='#8B4513')
    img.save('resources/texture2.bmp')
    print("✓ texture2.bmp (kittens)")

def create_unicorn_texture():
    img = Image.new('RGB', (512, 512), '#E0BBE4')
    draw = ImageDraw.Draw(img)
    colors = ['#957DAD', '#D291BC', '#FEC8D8', '#FFDFD3', '#E0BBE4']
    for y in range(0, 512, 64):
        for x in range(0, 512, 64):
            draw.rectangle([x, y, x+64, y+64], fill=random.choice(colors))
    for _ in range(40):
        x, y = random.randint(0, 512), random.randint(0, 512)
        r = random.randint(10, 30)
        draw.ellipse([x-r, y-r, x+r, y+r], fill='#FFFFFF')
    img.save('resources/texture3.bmp')
    print("✓ texture3.bmp (unicorns)")

def create_rainbow_texture():
    img = Image.new('RGB', (512, 512))
    draw = ImageDraw.Draw(img)
    colors = ['#FF0000', '#FF7F00', '#FFFF00', '#00FF00', '#0000FF', '#4B0082', '#9400D3']
    h = 512 // len(colors)
    for i, color in enumerate(colors):
        draw.rectangle([0, i*h, 512, (i+1)*h], fill=color)
    img.save('resources/texture4.bmp')
    print("✓ texture4.bmp (rainbow)")

if __name__ == '__main__':
    import os
    os.makedirs('resources', exist_ok=True)
    create_pony_texture()
    create_kitten_texture()
    create_unicorn_texture()
    create_rainbow_texture()
    print("\nAll textures created!")