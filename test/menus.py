import sys;sys.path.insert(0,'/home/claude/ba/test')
from run import T
from PIL import Image
out=[]
for mob,lang in ((False,'en-US'),(True,'fr-FR')):
    t=T(844,390,mobile=mob,lang=lang) if mob else T(960,540)
    def snap():
        t.shot('/tmp/q.png');im=Image.open('/tmp/q.png').convert('RGB');out.append(im.resize((960,int(im.height*960/im.width))))
    t.js("()=>{const b=__ba;b.begin({arms:{},teeth:200});b.enter('s5',10,14);b.run(5);b.S.onRelic({k:'arm',a:'c',fid:'x',cx:b.S.P.cx,cy:b.S.P.cy,x:0,y:0});b.run(50)}");snap()
    t.js("()=>{const b=__ba;b.S.mode='play';b.M.relic=null;b.M.menu=null;b.shop&&b.shop();b.run(20)}");snap()
    t.js("()=>{const b=__ba;b.S.mode='ctrl';b.M.menu={items:[{s:()=>'OK',f(){}}],i:0};b.run(5)}");snap()
    print(t.js("()=>[__ba.S.mode,__ba.M.err||'']"),set(t.log));t.close()
H=max(i.height for i in out);im=Image.new('RGB',(1920,H*3))
for i,f in enumerate(out): im.paste(f,((i//3)*960,(i%3)*H))
im.save('/tmp/menus.png')
