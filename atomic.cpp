#include   "raylib.h"
#include <iostream>
#include <vector>
#include <cmath>

using namespace std;
int screenHeight=700,screenWidth=700;
int px=screenWidth/2;
int py=screenHeight/2;

class electron
{
    public:
        double angle,r,z=2.0,w,x,y;
        

        electron(double angel,double W,double radius)
        {
            angle=angel;
            w=W;
            r=radius;
            x=r*cosf(angle)+px;
            y=r*sinf(angle)+py;
        }

        void draw(){
            DrawCircle( x, y, z,WHITE);
        }

        void update()
        {
            angle+=w/60; 
            x=px+r*cosf(angle);
            y=py+r*sinf(angle);
        }
};

int main()
{

    
    int atomicNumber;
    
//Default-values----------------
    double w=1.0,r=20.0;
//-------------------------------
    cout<<"Please enter Atomic number in range(1-20):"<<endl;
    cin>>atomicNumber;
    if(atomicNumber>20)
    {
        cout<<"Sorry out of range";
        return 0;
    }
//Initialize Raylib----------------------------------------------------
    InitWindow(screenWidth,screenHeight,"Atomic-Structure");

    SetTargetFPS(60);
    
    electron proton(0,0,0);

//Storing names of electrons to update
    vector <electron> electrons;
    vector <int> shellMaxEle={2,8,8,18};

//Making for loop to automate
    int remaining=atomicNumber;
    for(int n=1;n<=4;n++)
    {
        for(int k=0;k<min(shellMaxEle[n-1],remaining);k++)
        {
            electron e(2*PI/shellMaxEle[n-1]*k,w/n,r*n*n);
            electrons.push_back(e);
        }
        remaining-=shellMaxEle[n-1];
        if(remaining<=0)
            break;
    }
    

// Main screen-----------------------------------------------------
    while(!WindowShouldClose())
    {
        
        BeginDrawing();
        ClearBackground(BLACK);
        //Drawing Proton
        proton.z=5.0;
        proton.draw();

        
        //Electron by using if statements
        for(int i=0;i<electrons.size();i++)
        {
            electrons[i].update();
            electrons[i].draw();
        }
        EndDrawing();

    }

    CloseWindow();
    return 0;

}