from proc import *
import glob
def pic(n,src,w,h,crop=None,cols=56,gain=1):
    a=load(src)
    if crop: a=np.ascontiguousarray(a[crop[1]:crop[3],crop[0]:crop[2]])
    save(n,quant(grade(sharp(area(a,w,h),.8),gain),cols),ui=True)
pic('title_bg','ui/title_2',672,288,cols=64);pic('title_bg2','ui/title_3',672,288,cols=64)
S=96
pic('por_dolly','ui/dolly_2',S,S,(100,0,520,420),32);pic('por_oldnail','ui/oldnail_2',S,S,(70,20,590,540),32)
pic('por_harvest','ui/harvest_1',S,S,(60,60,580,580),32);pic('por_penny','ui/penny_1',S,S,(100,10,600,510),32);pic('por_operator','ui/operator_1',S,S,(70,40,570,540),24)
import os
pic('por_sowking','ui/sow_3',S,S,(70,0,570,500),32)
pic('card_gut','t/alley_a',256,108,(180,190,1410,709),40,1.2);pic('card_sla','t/abattoir',256,108,(0,95,840,449),40);pic('card_corn','t/corn',256,108,(0,60,1024,492),40);pic('card_cel','cel/wall2_1',256,108,(0,60,1024,492),40)
