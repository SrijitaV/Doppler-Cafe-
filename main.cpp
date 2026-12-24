#include <raylib.h>
#include <algorithm>
#include <vector>
#include "physics.hpp"

constexpr int W=1120, H=680;
constexpr float scale=4; // pixels per metre
constexpr int listenerX=560, listenerY=356;
const Color ink=GetColor(0x262339ff), cream=GetColor(0xffedcaff),
    coral=GetColor(0xf16e50ff), mint=GetColor(0x8ee2caff);
struct Customer { const char* name; float speed, hz; int y; };
const Customer menu[]={
    {"Bicycle",8,800,446}, {"Car",25,250,446},
    {"Ambulance",40,700,446}, {"Witch",80,500,192}
};
struct Ring {float x, y, radius;};

void scene() {
    DrawRectangleGradientV(0,0,W,410,GetColor(0xa69acfff),GetColor(0xffbb88ff));
    DrawCircle(840,210,82,cream);
    for(int i=0;i<24;i++){
        int h=45+(i*71)%105;
        DrawRectangle(i*50,395-h,48,h,GetColor(0xba8695ff));
        for(int j=0;j<3;j++) DrawRectangle(i*50+9+j*12,410-h,6,10,cream);
    }
    for(int x:{35,93,157,915,980,1060}){
        DrawRectangle(x-5,300,10,96,ink);
        DrawCircle(x,293,42,GetColor(0x376063ff));
        DrawCircle(x-10,278,29,GetColor(0x548276ff));
    }
    DrawRectangle(0,392,W,145,GetColor(0x444158ff));
    DrawRectangle(0,387,W,9,cream);
    for(int i=0;i<W;i+=90) DrawRectangle(i,503,47,4,cream);
    DrawRectangle(215,210,270,177,cream);
    DrawRectangle(239,275,219,112,ink);
    DrawRectangle(250,283,115,83,GetColor(0xffbc68ff));
    DrawRectangle(305,283,6,83,ink);
    DrawCircle(438,336,4,cream);
    DrawRectangle(215,168,270,48,ink);
    DrawText("DOPPLER CAFE",246,180,26,cream);
    for(int i=0;i<11;i++){
        Color c=i%2?cream:coral;
        DrawRectangle(196+i*28,216,28,33,c);
        DrawCircle(210+i*28,249,14,c);
    }
    DrawRectangle(555,364,11,23,ink);
    DrawCircle(listenerX,listenerY,12,ink);
    DrawCircle(listenerX,listenerY,5,mint);
    DrawText("YOU",541,317,18,ink);
    DrawRectangle(591,365,51,5,ink);
    DrawRectangle(614,370,5,17,ink);
    DrawRectangle(605,351,20,14,cream);
    DrawCircleLines(627,357,5,cream);
    for(int i=0;i<3;i++) DrawCircle(615+int(3*sin(GetTime()*3+i)),345-i*7,2,cream);
}

void customer(int id,int x,int y,int dir) {
    if(id==3){
        DrawLineEx({float(x-52*dir),float(y+16)},{float(x+46*dir),float(y+8)},5,ink);
        DrawCircle(x-50*dir,y+16,12,coral);
        DrawCircle(x,y-14,12,cream);
        DrawTriangle({float(x),float(y-52)},{float(x-19),float(y-20)},{float(x+19),float(y-20)},ink);
        DrawRectangle(x-27,y-22,54,5,ink);
        DrawRectangle(x-12,y-3,24,17,ink);
        for(int i=1;i<6;i++) DrawCircle(x-dir*(60+i*13),y+int(12*sin(i+GetTime()*4)),6-i,cream);
        return;
    }
    if(id==0){
        for(int dx:{-25,25}){
            DrawCircleLines(x+dx,y+15,16,cream);
            DrawLine(x+dx,y+15,x,y-8,mint);
        }
        DrawLine(x-25,y+15,x+25,y+15,mint);
        DrawRectangle(x-5,y-18,10,21,coral);
        DrawCircle(x,y-25,8,cream);
        return;
    }
    DrawRectangleRounded({float(x-56),float(y-14),112,34},.4f,6,id==2?cream:coral);
    DrawRectangle(x-39,y-34,76,25,id==2?cream:coral);
    DrawRectangle(x+(dir>0?10:-32),y-29,22,17,ink);
    if(id==2){
        DrawRectangle(x-56,y+4,112,5,coral);
        DrawRectangle(x-18,y-27,6,20,coral);
        DrawRectangle(x-25,y-20,20,6,coral);
        DrawRectangle(x-10,y-42,20,8,coral);
    }
    DrawCircle(x+dir*50,y-4,4,cream);
    for(int dx:{-33,33}){
        DrawCircle(x+dx,y+20,12,ink);
        DrawCircle(x+dx,y+20,5,cream);
    }
}

int main(){
    InitWindow(W,H,"The Doppler Cafe");
    SetTargetFPS(60);
    InitAudioDevice();
    Music tone{};
    if(IsAudioDeviceReady())
        tone=LoadMusicStream(TextFormat("%stone.wav",GetApplicationDirectory()));
    bool audio=IsMusicValid(tone);
    if(audio){tone.looping=true; SetMusicVolume(tone,0); PlayMusicStream(tone);}
    int id=2, dir=1;
    float x=0, speed=menu[id].speed, timer=0;
    bool paused=false, muted=false, visible=true;
    std::vector<Ring> waves;
    auto reset=[&](){
        x=dir>0?0:W;
        waves.clear();
        timer=0;
    };
    while(!WindowShouldClose()){
        for(int i=0;i<4;i++) if(IsKeyPressed(KEY_ONE+i)){
            id=i; speed=menu[i].speed; reset();
        }
        if(IsKeyPressed(KEY_R)) dir=-dir;
        if(IsKeyPressed(KEY_ENTER)) reset();
        if(IsKeyPressed(KEY_SPACE)) paused=!paused;
        if(IsKeyPressed(KEY_M)) muted=!muted;
        if(IsKeyPressed(KEY_W)) visible=!visible;
        float dt=std::min(GetFrameTime(),0.05f);
        speed=std::clamp(speed+dt*40*(IsKeyDown(KEY_UP)-IsKeyDown(KEY_DOWN)),0.f,150.f);
        const Customer& c=menu[id];
        float vx=dir*speed;
        if(!paused){
            x+=vx*scale*dt;
            if(x>W+75 || x< -75) reset();
            // Store emission centres permanently. Each ring travels on its own.
            for(auto& wave:waves) wave.radius+=soundSpeed*scale*dt;
            timer-=dt;
            if(timer<=0){
                waves.push_back({x-vx*scale*(-timer),float(c.y),-timer*soundSpeed*scale});
                timer+=0.085f;
            }
            waves.erase(std::remove_if(waves.begin(),waves.end(),
                [](Ring r){return r.radius>1250;}),waves.end());
        }
        float dx=(listenerX-x)/scale, dy=(listenerY-c.y)/scale;
        float radial=radialSpeed(dx,dy,vx);
        float hz=heard(c.hz,radial);
        if(audio){
            SetMusicPitch(tone,hz/1046.57f); // measured pitch of the supplied test tone
            SetMusicVolume(tone,(paused||muted)?0.f:0.22f/(1+std::hypot(dx,dy)/45));
            UpdateMusicStream(tone);
        }
        BeginDrawing();
        ClearBackground(ink);
        scene();
        if(visible) for(auto wave:waves)
            DrawCircleLines(int(wave.x),int(wave.y),wave.radius,Fade(Color{255,255,255,255},.72f*(1-wave.radius/1250)));
        customer(id,int(x),c.y,dir);
        DrawRectangleRounded({24,22,1072,67},.3f,8,ink);
        DrawText("THE DOPPLER CAFE",45,43,26,cream);
        for(int i=0;i<4;i++)
            DrawText(TextFormat("%d  %s",i+1,menu[i].name),380+i*178,47,19,id==i?mint:cream);
        DrawRectangle(0,537,W,143,ink);
        const char* labels[]={"SPEED","SOURCE","HEARD","MOTION"};
        for(int i=0;i<4;i++) DrawText(labels[i],38+i*267,555,15,mint);
        DrawText(TextFormat("%.1f m/s",speed),38,577,28,cream);
        DrawText(TextFormat("%.0f Hz",c.hz),305,577,28,cream);
        DrawText(TextFormat("%.1f Hz",hz),572,577,28,mint);
        DrawText(paused?"Paused":speed==0?"Stopped":fabs(radial)<.1?"Passing":radial>0?"Approaching":"Receding",839,577,26,cream);
        DrawText("UP/DOWN  Speed      R  Reverse      SPACE  Pause      W  Waves      ENTER  Replay",38,636,17,cream);
        DrawText(!audio?"Audio unavailable":muted?"M  Unmute":"M  Mute",925,636,16,mint);
        EndDrawing();
    }
    if(audio) UnloadMusicStream(tone);
    if(IsAudioDeviceReady()) CloseAudioDevice();
    CloseWindow();
}
