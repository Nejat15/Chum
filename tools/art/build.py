import subprocess,os
from sheet import pam
V='head hair=1 age=1 pearl=1 cloth=.3 cy=-.2 hw=2.05 '
H='head beard=2 age=1 cloth=.3 '
T='head hair=3 bow=1 cloth=.8 '
C='head hair=2 cloth=.12 '
D='head hat=1 must=1 cloth=.7 age=.6 cy=-.15 hw=2.1 '
P='head hair=4 cloth=.7 stripe=1 apron=1 nose=.85 hw=2.05 cy=-.4 '
J={
'title':'title open=.075 iris=.075 look=.7 age=.7 gaunt=.7 seed=4 lx=-.15 ly=.95 lz=.45 hw=2.3 cy=-.95 mw=.36 expo=1.35',
'voss0':V+'gaunt=.6 open=.04 crowd=1','voss1':V+'gaunt=.7 open=.05 mw=.33 mc=.7 slitp=1 crowd=2 yaw=.12',
'voss2':V+'gaunt=.85 mw=.42 mc=1 mo=.03 teeth=1 slitp=1 gill=1 w=1 open=.055 crowd=3 yaw=-.1 roll=.08','voss3':V+'gaunt=1 mw=.52 mc=1.3 mo=.08 teeth=1.5 slitp=2 gill=1.4 w=2 open=.075 crowd=4 roll=-.14 pitch=.1',
'hal0':H+'tat=1.70 yaw=.38 hw=1.8 gaunt=.45 cy=-.48 crowd=1 ly=.42 lx=-.7','hal1':H+'tat=1.70 yaw=.30 hw=1.8 gaunt=.65 cy=-.48 open=.065 iris=.05 crowd=2 ly=.42 lx=-.7','hal2':H+'tat=1.70 yaw=.36 gaunt=1 open=.09 iris=.045 mo=.04 crowd=4 hw=1.75 cy=-.48 roll=.1 ly=.38 lx=-.7',
'tomas0':T+'age=.12 gaunt=.6 open=.055 crowd=1','tomas2':T+'age=.25 gaunt=.8 open=.07 slitp=1 mw=.36 mc=.9 crowd=3 yaw=.1','tomas3':T+'age=.4 gaunt=1 open=.075 w=2 slitp=2 mw=.52 mc=1.4 mo=.09 teeth=1.4 gill=1.4 crowd=5 roll=.12',
'cor0':C+'glass=1 age=.25 gaunt=.6 crowd=1 yaw=-.18','cor1':C+'glass=1 age=.3 gaunt=.7 mw=.34 mc=.8 mo=.015 teeth=1 crowd=2 open=.055','cor2':C+'age=.35 gaunt=.8 mw=.42 mc=1.1 mo=.04 teeth=1.2 slitp=1 gill=1 crowd=3 open=.065 yaw=.12','cor3':C+'age=.4 gaunt=1 w=2 mw=.54 mc=1.3 mo=.10 teeth=1.8 slitp=2 gill=1.4 crowd=4 open=.08 roll=-.1 hw=1.7 cy=-.4',
'nine':'nine','dole0':D+'open=.03 mc=.8 gaunt=.5','dole1':D+'open=.05 slitp=1 mc=1.1 mw=.36 gaunt=.7','dole2':D+'open=.06 slitp=1 mc=1.4 mw=.44 mo=.03 teeth=1 gaunt=.85 gill=1','dole3':D+'open=.07 slitp=2 mc=1.5 mw=.55 mo=.08 teeth=1.5 gaunt=1 gill=1.4 w=2 roll=.15',
'pim0':P+'age=0 gaunt=.4 open=.055 mc=.25 asym=.8','pim1':P+'age=0 gaunt=.55 open=.06','pim2':P+'age=.12 gaunt=.8 open=.085 iris=.05 mo=.03 mw=.22 roll=.06','pimx':P+'age=.1 gaunt=1 open=.08 slitp=1 mw=.46 mc=1.3 mo=.05 teeth=1 gill=1.2 w=1 roll=-.12',
'end_shore':'head hw=.95 cy=-.55 mw=.5 mc=1.2 mo=.10 teeth=1 age=.6 gaunt=.8','end_self':'cloche','end_boat':'boat expo=2',
'pan':'pan expo=1.25','plate':'plate','garn0':'garn kind=0','garn1':'garn kind=1','garn2':'garn kind=2',
}
for n in range(1,8):J[f'galley{n}']=f'galley night={n} seed={n} cy=.28 hw=2.05'
for k in range(9):
    J[f'it{k}']=f'item item={k}'
    if 0<k<8:J[f'cr{k}']=f'item item={k} close=1'
J['it5b']='item item=5 watch=1';J['cr5b']='item item=5 watch=1 close=1';J['it7b']='item item=7 scar=1';J['cr7b']='item item=7 scar=1 close=1'
for m in range(5):
    J[f'hl{m}']=f'handl mut={m}';J[f'hr{m}']=f'handr mut={m}'
    if m:J[f'hs{m}']=f'hands mut={m}'
for m in range(5):
    J[f'hl{m}c']=f'handl mut={m} cut=1';J[f'fg{m}']=f'pieces item=9 mut={m} hw=1.15'
    if m:J[f'hs{m}c']=f'hands mut={m} cut=1'
J['burn']='burn hw=.94 cx=0 cy=.0 lx=-.55 ly=.62 lz=.85'
J['burnb']=J['burn']+' band=1'
J['hs0c']='hands mut=0 cut=1';J['hs0']='hands mut=0'
for m in range(5):
    for c in(0,1):J[f'end_new{m}'+'c'*c]=f'hands close=1 mut={m} cut={c}'
for m in range(1,4):
    x=f'mut={m+1} noext=1'
    J[f'hr{m}n']='handr '+x;J[f'fg{m}n']='pieces item=9 hw=1.15 '+x
    for c in(0,1):
        t='n'+'c'*c;J[f'hl{m}{t}']=f'handl cut={c} '+x;J[f'hs{m}{t}']=f'hands cut={c} '+x;J[f'end_new{m}{t}']=f'hands close=1 cut={c} '+x
J['end_selfc']='cloche cut=1'
# every stage from raw to dish
J['pc8']='pieces item=8';J['bd']='board';J['it4s']='item item=4 shut=1';J['it6b']='item item=6 noring=1'
for k in range(8):
    J[f'ic{k}']=f'item item={k} clean=1'+(' shut=1' if k==4 else '')
    for t in range(3):J[f'ps{k}{t}']=f'pieces item={k} st={t}'
    for f in range(4):J[f'ds{k}{f}']=f'dish item={k} st=2 kind={f} hw=1.75 cy=-.02'
J['ic5b']='item item=5 clean=1 watch=1';J['ic7b']='item item=7 clean=1 scar=1'
for m in range(5):J[f'hf{m}']=f'handr noknife=1 cy=-.92 mut={m}'
for m in range(1,4):J[f'hf{m}n']=f'handr noknife=1 cy=-.92 noext=1 mut={m+1}'
# the rest of the ship
W='crowd=3 '
A='hair=5 glass=1 age=.8 nose=1.15 jaw=.85 '
Y='head hair=3 apron=1 cloth=.8 seed=3 cy=-.3 '
HP='tat=1.70 yaw=.38 hw=1.8 cy=-.48 ly=.42 lx=-.7 '
J.update({
'corr0':'corr hw=1.6 cx=0 cy=0 expo=1.4','corr1':'corr figs=1 hw=1.6 cx=0 cy=0 expo=1.4','corr2':'corr figs=5 hw=1.6 cx=0 cy=0 expo=1.4',
'deck0':'deck hw=1.9 cx=0 cy=.1','deck1':'deck figs=5 hw=1.9 cx=0 cy=.1','deck2':'deck figs=1 night=6 hw=1.9 cx=0 cy=.1',
'wall1':'wall w=.55 hw=2.0 cy=-.3 lx=-.9 ly=.4 lz=.35','wall2':'wall w=1 hw=2.0 cy=-.4 lx=-.9 ly=.4 lz=.35',
'radio':'radio hw=2.0 cy=0 lx=-.6 ly=.6 lz=.7','pool':'pool hw=2.6 cy=0 open=.05 age=.3 gaunt=.6 mw=.42 mc=1.2 lx=-.3 ly=.4 lz=1',
'ball':'ball hw=2.0 cx=0 cy=.35','table':'table hw=1.7 cx=0 cy=-.15',
'aurel':'head '+A+'gaunt=.5 cloth=.35 bow=1 open=.04 crowd=1 cy=-.2 hw=1.95','doc':'head hair=5 must=1 age=.7 gaunt=.8 cloth=.9 open=.06 slitp=1 mw=.34 mc=.6 yaw=-.15 cy=-.2 hw=1.9 expo=1.1',
'capt':'head hat=1 blank=1 cloth=.12 gaunt=.7 cy=-.12 hw=2.1 expo=1.35','chefl':'head hair=0 frost=1 apron=1 cloth=.8 gaunt=1 age=.6 open=.0 mw=.3 mo=.02 cy=-.3 hw=1.9','chefl2':'head hair=0 frost=1 apron=1 cloth=.8 gaunt=1 age=.6 open=.075 iris=.045 mw=.3 mo=.05 cy=-.3 hw=1.9',
'maw':'head hair=2 cloth=.12 hw=.85 cy=-.55 gaunt=.8 mw=.40 mo=.26 teeth=1.6 age=.3',
'you0':Y+'age=.5 gaunt=.75 open=.05','you1':Y+'age=.6 gaunt=1 open=.07 mw=.42 mc=.6 mo=.05 teeth=1.6 gill=1 slitp=1 w=1','youb':Y+'blank=1 gaunt=.7',
'mvoss':V+W+'gaunt=.8 mask=2','uvoss':V+W+A.replace('hair=5 ','')+'gaunt=.7 open=.06','mcor':C+W+'mask=3','ucor':C+W+'blank=1 gaunt=.8',
'mtomas':T+W+'mask=1','utomas':T.replace('hair=3','hair=6')+W+'open=0 gaunt=.8 mw=.36 mc=.8','mdole':D+W+'mask=5',
'mhal':H+HP+W+'mask=1 seed=2','uhal':H+HP+W+'hollow=1','uhal1':H+HP+W+'gaunt=.9 open=.08 iris=.045 mo=.03',
'mpim':P+W+'mask=4','upim':P+W+'age=.12 gaunt=.8 open=.085 iris=.05 mo=.03 mw=.22','upimx':P+W+'age=.1 gaunt=1 open=.08 slitp=1 mw=.46 mc=1.3 mo=.05 teeth=1 gill=1.2 w=1',
})
O=' crowd=0 only=1'
for a,k in(('kvoss','mvoss'),('kcor','mcor'),('ktomas','mtomas'),('kdole','mdole'),('khal','mhal'),('kpim','mpim')):J[a]=J[k]+O
J['kyou']=Y+'mask=1'+O;J['kyou0']=J['you0']+O;J['kyou1']=J['you1']+O
if __name__=='__main__':
    import sys
    os.makedirs('../../img',exist_ok=True)
    for k,a in J.items():
        if len(sys.argv)>1 and k not in sys.argv[1:]:continue
        a=a.split();subprocess.run(['./r',a[0],'/tmp/b.pam','840']+a[1:],check=True)
        im=pam('/tmp/b.pam');sp=a[0] in('handl','handr','pieces','garn') or 'only=1' in a
        (im if sp else im.convert('RGB')).save(f'../../img/{k}.webp',quality=62,method=5)
    print('done')
