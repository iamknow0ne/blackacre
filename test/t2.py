import sys;sys.path.insert(0,'/home/claude/ba/test')
from run import T
from PIL import Image
t=T();t.js("()=>{__ba.begin();__ba.enter('g1',26,14);__ba.S.place=null;__ba.S.save.ab;}")
fr=[]
def g(n,k,p=[]): t.js("([n,k,p])=>__ba.run(n,k,p)",[n,k,p]);t.shot('/tmp/f.png');fr.append(Image.open('/tmp/f.png').convert('RGB').crop((240,130,900,480)).resize((660,350)))
g(20,{'right':1});g(8,{'right':1,'jump':1},['jump']);g(14,{'right':1,'jump':1});g(14,{'right':1});g(20,{});g(8,{},['melee']);g(3,{});g(14,{},['melee']);g(3,{});g(16,{},['melee']);g(6,{});g(60,{});g(3,{'up':1,'right':1},['shoot'])
g(30,{});g(2,{'up':1},['melee']);g(5,{'up':1})
W=3;im=Image.new('RGB',(660*W,350*((len(fr)+W-1)//W)))
for i,f in enumerate(fr): im.paste(f,((i%W)*660,(i//W)*350))
im.save('/tmp/moves.png');print(t.js('()=>[__ba.M.err,__ba.S.P.st,__ba.S.P.cx,__ba.S.P.fy]'));t.close()
