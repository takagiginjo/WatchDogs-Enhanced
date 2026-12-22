// Watch Dogs Enhanced Unified experimental post-NGX effects.
#pragma once
const char kUnifiedEffectsSource[] = R"(
cbuffer Settings : register(b0) {
    float MotionAmount, MotionRadius, Samples, PassMode;
    float Defocus, DefocusRadius, CA, Bloom;
    float Exposure, Contrast, Saturation, DefocusStart;
};
Texture2D<float4> Scene : register(t0);
Texture2D<float2> Motion : register(t1);
Texture2D<float> Depth : register(t2);
RWTexture2D<float4> Target : register(u0);
SamplerState Linear : register(s0);
float3 colorAt(float2 uv) { return Scene.SampleLevel(Linear, saturate(uv), 0).rgb; }
int2 renderPixel(float2 uv, uint2 size) {
    return clamp(int2(saturate(uv)*float2(size)), int2(0,0), int2(size)-1);
}
float3 bright(float3 c) {
    float l = dot(c, float3(.2126,.7152,.0722));
    return c * smoothstep(.65,1.0,l);
}
[numthreads(8,8,1)]
void main(uint3 id : SV_DispatchThreadID) {
    uint2 size; Target.GetDimensions(size.x,size.y);
    if(any(id.xy>=size)) return;
    float2 uv=(float2(id.xy)+.5)/float2(size);
    float4 center=Scene.Load(int3(id.xy,0));
    float3 c=center.rgb;
    // Lens dispersion is sampled into its own scene texture BEFORE vector blur.
    // It is then integrated by both subsequent blur filters, not added as a
    // sharp channel delta over the softened output.
    if(PassMode<.5) {
        float2 r=uv*2-1;
        float scale=float(size.y)/1080.0;
        float edgeFade=smoothstep(0,max(1,8*scale),min(min(id.x,size.x-1-id.x),min(id.y,size.y-1-id.y)));
        float2 shift=r*dot(r,r)*CA*1.5*scale*edgeFade/float2(size);
        c=float3(colorAt(uv+shift).r,center.g,colorAt(uv-shift).b);
    } else if(PassMode<1.5) {
        uint2 rsize; Motion.GetDimensions(rsize.x,rsize.y);
        int2 rp=renderPixel(uv,rsize);
        float2 v=Motion.Load(int3(rp,0))*float2(size)/float2(rsize);
        float d=Depth.Load(int3(rp,0));
        if(all(isfinite(v)) && isfinite(d)) {
            float2 travel=v*MotionAmount;
            travel*=min(1.0,MotionRadius/max(length(travel),.001));
            if(length(travel)>.35) {
                float3 sum=c*2; float weight=2;
                int taps=Samples>12?16:8;
                [loop] for(int i=0;i<taps;++i) {
                    float t=(i+.5)/float(taps)-.5;
                    float2 q=uv+t*travel/float2(size);
                    if(any(q<0)||any(q>1)) continue;
                    int2 tp=renderPixel(q,rsize);
                    float2 tv=Motion.Load(int3(tp,0))*float2(size)/float2(rsize);
                    float td=Depth.Load(int3(tp,0));
                    if(!all(isfinite(tv))||!isfinite(td)) continue;
                    float tol=1.5+.20*max(length(v),length(tv));
                    float vw=1-smoothstep(tol,3*tol,length(tv-v));
                    float dz=max(.00015,.08*max(abs(1-d),abs(1-td)));
                    float dw=1-smoothstep(dz,3*dz,abs(td-d));
                    float w=vw*dw*(1-.9*abs(t));
                    sum+=colorAt(q)*w; weight+=w;
                }
                c=sum/weight;
            }
        }
    } else {
        float2 r=uv*2-1;
        float edge=smoothstep(clamp(DefocusStart,.05,.95),1.0,length(r));
        float2 px=1.0/float2(size);
        float scale=float(size.y)/1080.0;
        if(Defocus>0 && DefocusRadius>0 && edge>0) {
            float defocusFade=smoothstep(0,max(1,DefocusRadius*scale),min(min(id.x,size.x-1-id.x),min(id.y,size.y-1-id.y)));
            float2 radius=px*(DefocusRadius*scale*edge*defocusFade);
            float3 blur=c*2; float total=2;
            [unroll] for(int i=0;i<12;++i) {
                float a=float(i)*.5235987756;
                float2 dir=float2(cos(a),sin(a));
                blur+=colorAt(uv+dir*radius)*.5;
                blur+=colorAt(uv+dir*radius*.5);
                total+=1.5;
            }
            c=lerp(c,blur/total,saturate(Defocus*edge));
        }
        if(Bloom>0) {
            float3 glow=0;
            [unroll] for(int j=0;j<8;++j) {
                float a=float(j)*.7853981634;
                float2 off=float2(cos(a),sin(a))*px*scale;
                glow+=bright(colorAt(uv+off*4))+bright(colorAt(uv+off*9));
            }
            c+=glow*(Bloom/16);
        }
        c=max(c,0)*exp2(Exposure);
        c=(c-.5)*Contrast+.5;
        float lum=dot(c,float3(.2126,.7152,.0722));
        c=lerp(lum.xxx,c,Saturation);
    }
    Target[id.xy]=float4(saturate(c),center.a);
}
)";
