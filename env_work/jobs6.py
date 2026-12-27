exec(open('jobs.py').read().split('# ---- GUT')[0])
UI=P+"dark, horror, dramatic rim lighting, "
a('ui','sow',640,640,UI+"portrait of a monstrous giant butcher with a pig head, snout, floppy ears, tusks, small eyes, wearing a crown made of rusty meat hooks, bloody leather apron, orange backlight",(1,2,3))
json.dump(sum(J.values(),[]),open('extra5.json','w'))
