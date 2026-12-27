# screenshots of rooms: rooms.py out.png room:x[:y] ...
import sys;sys.path.insert(0,'/home/claude/ba/test')
from run import T
from PIL import Image
t=T(960,540);out=sys.argv[1];ims=[]
for a in sys.argv[2:]:
    p=a.split(':');y=int(p[2]) if len(p)>2 else 14
    t.js("([id,x,y])=>{const b=__ba;b.begin({ab:{dash:1,shotgun:1,hook:1,spurs:1}});b.enter(id,x,y);b.S.place=null;b.S.P.inv=99;b.run(70);b.S.place=null}",[p[0],float(p[1]),y]);t.shot('/tmp/r.png');ims.append(Image.open('/tmp/r.png').convert('RGB'))
W=2;im=Image.new('RGB',(960*W,540*((len(ims)+1)//2)))
for i,f in enumerate(ims): im.paste(f,((i%W)*960,(i//W)*540))
im.save(out);print(t.js('()=>__ba.M.err'),[l for l in t.log if '404' not in l and 'missing' not in l][:5]);t.close()
