//BSCS26068

#include "picture.h"
#include "helper.h"
#include "raylib.h"
#include <iostream>
using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.
void grey(Picture& img){
int y=0;
while (y<img.H){
int x=0;
while(x<img.W){
int sum =img.pic[y][x][0]+ img.pic[y][x][1]+ img.pic[y][x][2];
int pix=sum/3;
img.pic[y][x][0]=pix;
img.pic[y][x][1]=pix;
img.pic[y][x][2]=pix;

x++;
}



y++;
}
}

void red(Picture& img){
int y=0;
while (y<img.H){
int x=0;
while(x<img.W){


img.pic[y][x][1]=0;
img.pic[y][x][2]=0;

x++;
}



y++;
}
}

void tint(Picture& img,int r,int g,int b){
int y=0;

while(y<img.H)
{
int x=0;
while(x<img.W)
{
int nr=img.pic[y][x][0]+r;

int ng=img.pic[y][x][1]+g;

int nb=img.pic[y][x][2]+b;
if(nr>255)
{nr=255;}
if(ng>255)
{ng=255;}
if(nb>255)
{nb=255;}

img.pic[y][x][0]=nr;
img.pic[y][x][1]=ng;
img.pic[y][x][2]=nb;


x++;
}
y++;
}
}



int main() {
    img.W = 800;
    img.H = 600;

    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = 255;
            img.pic[y][x][1] = 255;
            img.pic[y][x][2] = 255;
            x++;
        }
        y++;
    }

    cout << "Hold left mouse: paint | Click: print position | Q: quit\n";

    while (display(img, 60)) {
         if(is_key_pressed('R')){

                red(img);
            }

            if(is_key_pressed('J')){

                grey(img);
            }
            if(is_key_pressed('T'))
            {
                tint(img,0,0,50);
            }
            
        // is_key_pressed: true only ONCE per key press
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }

        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
        }

        // is_mouse_left_down: true in EVERY frame while the button is held
        if (is_mouse_left_down()) {
            Position pos = get_mouse_pos();
           
            
            // 5x5 patch (25 pixels around cursor), clamped to image bounds
            int dy = -2;
            while (dy <= 2) {
                int dx = -2;
                while (dx <= 2) {
                    int px = pos.x + dx;
                    int py = pos.y + dy;
                    if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
                        img.pic[py][px][0] = 255;
                        img.pic[py][px][1] = 255;
                        img.pic[py][px][2] = 0;
                    }
                    dx++;
                }
                dy++;
            }
        }
    }

    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
*/