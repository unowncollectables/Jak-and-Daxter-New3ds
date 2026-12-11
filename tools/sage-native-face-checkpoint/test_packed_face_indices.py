"""ROM-free check of the native loader's observed stable weight partition."""
from struct import pack,unpack_from
from make_scene_e_face import partition_ids,remap_sparse
weights=((1/3,1/3,1/3),(1.,0.,0.),(.5,.5,0.),(0.,-0.,1.),(0.,.5,.5),(.25,.25,.5))
name=b"fixture"
model=pack("<4sIIH",b"J3DM",1,1,len(name))+name+pack("<4I",4,len(weights),0,0)
model+=b"".join(bytes(40)+pack("<3f",*w) for w in weights)
# Runtime gets original indices [1,3,2,4,0,5]; inverse is file -> runtime.
got=partition_ids(model,"fixture")
assert got==[4,0,2,1,3,5]
frames,targets=3,2
data=pack("<4s5I",b"J3FM",1,len(weights),frames,targets,2)+bytes([64]*6)+bytes(2)
prefix=len(data)
data+=pack("<HH3fI3f",0,1,2.,4.,8.,1,1.,2.,3.)
data+=pack("<HH3fI3f",3,1,3.,5.,7.,0,3.,2.,1.)
dst=remap_sparse(data,got,len(weights),2)
assert unpack_from("<H",dst,prefix)[0]==4 and unpack_from("<H",dst,prefix+32)[0]==1
dst[prefix:prefix+2]=data[prefix:prefix+2];dst[prefix+32:prefix+34]=data[prefix+32:prefix+34]
assert dst==data
print("Packed face remap: mixed 1/2/3 influences and signed zero; all weights, base positions and deltas preserved.")
