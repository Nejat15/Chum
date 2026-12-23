import sys,subprocess
from PIL import Image
import numpy as np
def pam(p):
    b=open(p,'rb').read();i=b.index(b'ENDHDR\n')+7;h=dict(l.split(' ',1) for l in b[:i].decode().split('\n') if ' ' in l);W=int(h['WIDTH']);return Image.fromarray(np.frombuffer(b[i:],np.uint8).reshape(W,W,4),'RGBA')
def sheet(jobs,size,cols,out):
    ims=[]
    for j in jobs:
        a=j.split();subprocess.run(['./r',a[0],'/tmp/x.pam',str(size)]+a[1:],check=True);im=pam('/tmp/x.pam');bg=Image.new('RGBA',im.size,(40,38,36,255));bg.alpha_composite(im);ims.append(bg.convert('RGB'))
    rows=-(-len(ims)//cols);o=Image.new('RGB',(cols*size,rows*size))
    for i,im in enumerate(ims):o.paste(im,(i%cols*size,i//cols*size))
    o.save(out)
if __name__=='__main__':sheet([l for l in open(sys.argv[1]).read().split('\n') if l.strip()],int(sys.argv[2]),int(sys.argv[3]),sys.argv[4])
