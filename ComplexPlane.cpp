#include "ComplexPlane.h"
#include <SFML/System/Vector2.hpp>
#include <cmath>
#include <complex>
#include <sstream>


    ComplexPlane::ComplexPlane(int pixelWidth, int pixelHeight){
        m_pixel_size.x = pixelWidth;
        m_pixel_size.y = pixelHeight;

        m_aspectRatio = (float) pixelHeight / (float) pixelWidth;

        m_plane_center.x = 0;
        m_plane_center.y = 0;

        m_plane_size.x = BASE_WIDTH;
        m_plane_size.y = BASE_HEIGHT * m_aspectRatio;

        m_zoomCount = 0;
        m_State = CALCULATING;

        
        m_vArray.setPrimitiveType(Points);
        m_vArray.resize(pixelWidth * pixelHeight);




    }



    void ComplexPlane::draw(RenderTarget& target, RenderStates states) const{

        target.draw(m_vArray);

    }



    void ComplexPlane::zoomIn(){

        m_zoomCount++;
        float xVar = BASE_WIDTH * pow(BASE_ZOOM, m_zoomCount);
        float yVar = BASE_HEIGHT * m_aspectRatio * pow(BASE_ZOOM, m_zoomCount);
        m_plane_size.x = xVar;
        m_plane_size.y = yVar;
        m_State = CALCULATING;
    }



    void ComplexPlane::zoomOut(){

        m_zoomCount--;
        float xVar = BASE_WIDTH * pow(BASE_ZOOM, m_zoomCount);
        float yVar = BASE_HEIGHT * m_aspectRatio * pow(BASE_ZOOM, m_zoomCount);
        m_plane_size.x = xVar;
        m_plane_size.y = yVar;
        m_State = CALCULATING;

    }



    void ComplexPlane::setCenter(Vector2i mousePixel){

        m_plane_center = mapPixelToCoords(mousePixel);
        m_State = CALCULATING;

    }



    void ComplexPlane::setMouseLocation(Vector2i mousePixel){

        m_mouseLocation = mapPixelToCoords(mousePixel);

    }



    void ComplexPlane::loadText(Text& text){

        stringstream ssText;
        ssText << "Mandelbrot Set" << endl;
        ssText << "Center: (" << m_plane_center.x << "," << m_plane_center.y << ")" << endl;
        ssText << "Cursor: (" << m_mouseLocation.x << "," << m_mouseLocation.y << ")" << endl;
        ssText << "Left-click to Zoom in" << endl;
        ssText << "Right-click to Zoom out" << endl;

        text.setString(ssText.str());
    }



    void ComplexPlane::updateRender(){

        if(m_State == CALCULATING){

            for (int j = 0; j < m_pixel_size.x; j++){

                for (int i = 0; i < m_pixel_size.y; i++){

                    m_vArray[j + i * m_pixel_size.x].position = { (float)j,(float)i };
                    Vector2i v1(j,i);
                    Vector2f vComp(mapPixelToCoords(v1));
                    int currIt = countIterations(vComp);
                    Uint8 r, g, b;
                    iterationsToRGB(currIt, r, g, b);
                    m_vArray[j + i * m_pixel_size.x].color = { r,g,b };
                }

            }
            m_State = DISPLAYING;

        }

    }



    int ComplexPlane::countIterations(Vector2f coord){

        complex<float> c((float)(coord.x), (float)(coord.y));
        complex<float> z(0.0, 0.0);
        int i = 0;
        //try this and it should be faster:
        while((z.real() * z.real() + z.imag() * z.imag()) < 4.0 && i < MAX_ITER)
        {
            z = z*z + c;
            i++;
        }

        if(i == MAX_ITER) return MAX_ITER;
        return i;
    }



    void ComplexPlane::iterationsToRGB(size_t count, Uint8& r, Uint8& g, Uint8& b){

        if(count == MAX_ITER){
            r = 0;
            g = 0;
            b = 0;
        } else if (count > 56){
            r = 255;
            g = 0;
            b = 0;
        } else if (count > 48){
            r = 0;
            g = 255;
            b = 0;
        } else if (count > 40){
            r = 0;
            g = 0;
            b = 255;
        } else if (count > 32){
            r = 255;
            g = 0;
            b = 255;
        } else if (count > 24){
            r = 0;
            g = 255;
            b = 255;
        } else if (count > 16){
            r = 255;
            g = 255;
            b = 0;
        } else if (count > 8){
            r = 255;
            g = 255;
            b = 255;
        } else {
            r = 128;
            g = 128;
            b = 128;
        }

    }



    Vector2f ComplexPlane::mapPixelToCoords(Vector2i mousePixel){

        float realX;
        float imY;

        float nX = (float) mousePixel.x;
        float nY = (float) mousePixel.y;

        float aX = 0.0;
        float aY = (float)m_pixel_size.y;

        float bX = (float)m_pixel_size.x;
        float bY = 0.0;

        float cX = m_plane_center.x - m_plane_size.x / 2.0;
        float cY = m_plane_center.y - m_plane_size.y / 2.0;

        float dX = m_plane_center.x + m_plane_size.x / 2.0;
        float dY = m_plane_center.y + m_plane_size.y / 2.0;


        realX = ( (nX - aX) / (bX - aX) ) * ( dX - cX) + cX;
        imY = ( (nY - aY) / (bY - aY) ) * ( dY - cY) + cY;

        return Vector2f(realX, imY);
    }


