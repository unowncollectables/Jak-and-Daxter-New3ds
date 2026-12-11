"""ROM-free check of exact GPU_RGBA8 layout and original clamp bits."""
from base64 import b64encode
from io import BytesIO
from struct import unpack_from
from PIL import Image
from pack_village_sector import Background
out = BytesIO()
img = Image.new('RGBA',(8,8),(240,128,0,39))
img.putpixel((0,0),(240,128,0,37))
img.putpixel((1,0),(0,64,240,128))
img.putpixel((0,1),(9,8,7,5))
img.save(out,format='PNG')
b=object.__new__(Background)
b.g={'images':[{'uri':'data:image/png;base64,'+b64encode(out.getvalue()).decode()}],
     'samplers':[{'wrapS':33071,'wrapT':10497}], 'textures':[{'source':0,'sampler':0}],
     'materials':[{'alphaMode':'MASK','pbrMetallicRoughness':{'baseColorTexture':{'index':0}}}]}
blob=b.texture(0,128)
assert unpack_from('<HHBBI',blob)==(8,8,4,0,256)
assert blob[10:22]==bytes((74,0,128,240,255,240,64,0,10,7,8,9))
assert b.material(0)==(0,'MASK',1<<16)
print('PASS: exact raw ABGR tiles, doubled/clamped PS2 alpha and sampler flags.')
