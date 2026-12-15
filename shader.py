from pathlib import Path
s='''uniform float4x4 ViewProj;
uniform texture2d image;
uniform float2 sizeIn;
uniform float2 stepOut;
uniform float strength;
sampler_state pt {Filter = Point; AddressU = Clamp; AddressV = Clamp;};
struct VertData { float4 pos : POSITION; float2 uv : TEXCOORD0; };
VertData VS(VertData v) {v.pos=mul(float4(v.pos.xyz,1.0),ViewProj);return v;}
float lum(float3 v){return dot(v,float3(0.5,1.0,0.5));}
float3 edge(float w,float a,float b,float c,float d,float e){
 float2 g=float2(d-b,e-a);
 float2 z=saturate(abs(g)/max(max(abs(float2(d,e)-c),abs(c-float2(b,a))),0.000001));
 return float3(g,dot(z,z))*w;
}
float4 tap(float2 off,float2 axis,float2 extent,float lob,float3 color){
 float2 v=float2(dot(off,axis),dot(off,float2(-axis.y,axis.x)))*extent;
 float d=min(dot(v,v),1.0/lob);
 float b=0.4*d-1.0;
 float a=lob*d-1.0;
 return float4(color,1.0)*((1.5625*b*b-0.5625)*a*a);
}
float4 Easu(VertData v):TARGET{
 float2 p=v.uv*sizeIn-0.5;
 float2 t=frac(p);
 float2 base=floor(p)+0.5;
'''
points=dict(zip("bcefghijk lno".replace(" ",""),[(0,-1),(1,-1),(-1,0),(0,0),(1,0),(2,0),(-1,1),(0,1),(1,1),(2,1),(0,2),(1,2)]))
for c,(x,y) in points.items():
 s+=f' float3 {c}=image.Sample(pt,(base+float2({x},{y}))/sizeIn).rgb;\n'
s+=' float3 grad='+'+\n'.join('edge('+w+','+','.join('lum('+c+')' for c in cs)+')' for w,cs in zip(['(1-t.x)*(1-t.y)','t.x*(1-t.y)','(1-t.x)*t.y','t.x*t.y'],['befgj','cfghk','fijkn','gjklo']))+''';
 float2 axis=dot(grad.xy,grad.xy)<0.000030517578125 ? float2(1,0):normalize(grad.xy);
 float q=grad.z*grad.z*0.25;
 float2 extent=float2(1.0+(1.0/max(abs(axis.x),abs(axis.y))-1.0)*q,1.0-0.5*q);
 float lob=0.5-0.29*q;
 float4 acc='''
s+='+\n'.join(f'tap(float2({x},{y})-t,axis,extent,lob,{c})' for c,(x,y) in points.items())+''';
 return float4(clamp(acc.rgb/acc.a,min(min(f,g),min(j,k)),max(max(f,g),max(j,k))),image.Sample(pt,v.uv).a);
}
float4 Rcas(VertData v):TARGET{
 float2 dx=float2(stepOut.x,0);
 float2 dy=float2(0,stepOut.y);
 float3 b=image.Sample(pt,v.uv-dy).rgb;
 float3 d=image.Sample(pt,v.uv-dx).rgb;
 float4 e=image.Sample(pt,v.uv);
 float3 f=image.Sample(pt,v.uv+dx).rgb;
 float3 h=image.Sample(pt,v.uv+dy).rgb;
 float3 lo=min(min(b,d),min(f,h));
 float3 hi=max(max(b,d),max(f,h));
 float3 limit=max(-min(lo,e.rgb)/max(4*hi,0.000001),(max(hi,e.rgb)-1.0)/max(4-4*lo,0.000001));
 float w=clamp(max(max(limit.r,limit.g),limit.b),-0.1875,0.0)*strength;
 return float4(saturate((e.rgb+w*(b+d+f+h))/(1+4*w)),e.a);
}
technique Draw {pass {vertex_shader=VS(v);pixel_shader=Easu(v);}}
technique Sharp {pass {vertex_shader=VS(v);pixel_shader=Rcas(v);}}
'''
import json
Path('shader.inc').write_text('\n'.join(json.dumps(x) for x in s.splitlines(True)))
