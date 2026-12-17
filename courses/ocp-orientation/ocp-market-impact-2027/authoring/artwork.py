"""Vector artwork used by the course logo and catalog poster."""
WHITE='#FFFFFF'
INK='#182B36'
INDIGO='#343895'
GREEN='#8DC63F'
TEAL='#14766F'
MINT='#CFE3D4'

def box(x,y,w,h,fill=WHITE,stroke='none',r=10,sw=2):
    return f'<rect x="{x}" y="{y}" width="{max(w,0):.2f}" height="{max(h,0):.2f}" rx="{r}" fill="{fill}" stroke="{stroke}" stroke-width="{sw}"/>'
def path(d,stroke=INK,sw=3,fill='none',extra=''):
    return f'<path d="{d}" stroke="{stroke}" stroke-width="{sw}" fill="{fill}" stroke-linecap="round" stroke-linejoin="round" {extra}/>'
def circle(x,y,r,fill,stroke='none',sw=2):
    return f'<circle cx="{x}" cy="{y}" r="{r}" fill="{fill}" stroke="{stroke}" stroke-width="{sw}"/>'
def group(body,x=0,y=0,k=1,o=1):
    if o<=0:return ''
    return f'<g transform="translate({x:.2f} {y:.2f}) scale({k})" opacity="{min(o,1):.3f}">{body}</g>'
def building(x,y,k=1,variant=0):
    w=108+variant*8
    a=path(f'M0 27 L33 8 L{w+30} 8 L{w} 27 Z',INK,2,MINT)
    a+=path(f'M{w} 27 L{w+30} 8 L{w+30} 70 L{w} 89 Z',INK,2,'#A4BCBF')+box(0,27,w,62,WHITE,INK,r=0)
    for j in range(4):a+=box(8+j*22,42,14,10,'#668785',r=1)+box(8+j*22,60,14,12,'#BECFC9',r=1)
    a+=box(w-18,61,10,28,TEAL,r=1)
    return group(a,x,y,k)
