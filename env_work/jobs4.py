exec(open('jobs.py').read().split('# ---- GUT')[0])
W3=WALL+"distant view, "
a('gut','w1',1024,576,W3+"dirty brown brick tenement building facade, two rows of narrow windows with glowing teal broken glass, fire escape, drain pipes, cables, peeling posters",(1,2,3))
a('gut','w4',1024,576,W3+"grey brick back alley building facade, rows of small dark windows and steel doors, air conditioners, thick pipes, ventilation ducts, single lit window",(1,2,3))
json.dump(sum(J.values(),[]),open('extra3.json','w'))
