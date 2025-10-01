#include <iostream>
#include <cmath>
#include "BMP.h"

int main(){
    // set up the canvas to 2000 × 2000
    int width=2000;
    int height=2000;
    BMP bmpNew(width, height, false);
    bmpNew.fill_region(0,0,width, height, 0, 0, 0, 0);

    //(x^2/360000)+(y^2/640000)=1
    //semi-major axis
    int a=600;
    //semi-minor axis
    int b=800;
    
    //midpoint of image
    int centerx=width/2;
    int centery=height/2;

    //start from the top (0,b)
    int x=0;
    int y=b;
    long sq_a=long(a)*a;
    long sq_b=long(b)*b;

    //F(x,y)=b^2x^2+a^2y^2−a^2b^2

    //dx=2b^2x
    long dx=2*sq_b*x;
    //dy=2a^2y
    long dy=2*sq_a*y;

    //decision parameter for region1
    //d1​=F(1,b−0.5)
    long d1=sq_b-sq_a*b+0.25*sq_a;

    //region1: slope<1 (dx<dy)
    while (dx<dy){
        // third quadrant: (px,py)=(cx−x, cy−y)
        int pixel_x=centerx-x;
        int pixel_y=centery-y;
        bmpNew.set_pixel(pixel_x, pixel_y, 255, 255, 255, 0);

        //if d1<0, midpoint lies inside ellipse
        if(d1<0){
            x++;
            dx=dx+2*sq_b;
            d1=d1+dx+sq_b;
        }
        //if d1>=0, midpoint lies outside ellipse
        else{
            x++;
            y--;
            dx=dx+2*sq_b;
            dy=dy-2*sq_a;
            d1=d1+dx-dy+sq_b;
        }
    }

    //d2​=F(x+0.5,y−1)
    long d2=sq_b*(x+0.5)*(x+0.5)+(sq_a)*(y-1)*(y-1)-(sq_a*sq_b);
    //region2: slope>=1 (dx>dy)
    while(y>=0){
        // third quadrant: (px,py)=(cx−x, cy−y)
        int pixel_x=centerx-x;
        int pixel_y=centery-y;
        bmpNew.set_pixel(pixel_x, pixel_y, 255, 255, 255, 0);

        //midpoint lies outside ellipse
        if(d2>0){
            y--;
            dy=dy-2*sq_a;
            d2=d2+sq_a-dy;
        }
        //midpoint lies inside ellipse
        else{
            x++;
            y--;
            dx=dx+2*sq_b;
            dy=dy-2*sq_a;
            d2=d2+dx-dy+sq_a;
        }

    }

    bmpNew.write("output.bmp");
    return 0;
}