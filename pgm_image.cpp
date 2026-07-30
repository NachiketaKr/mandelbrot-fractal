#include "pgm_image.h"
#include <fstream>
#include <string>

array2D::array2D(int xResolution, int yResolution) {
    xRes = xResolution;
    yRes = yResolution;
    xtable = new float*[yRes];
    for (int i = 0; i < yRes; i++) {
        xtable[i] = new float[xRes];
    }
    for(int i=0; i<yRes; i++){
        for(int j=0; j<xRes; j++){
            xtable[i][j] = 255;
        }
    }
}

void array2D::getSize(int& xResolution, int& yResolution) {
    xResolution = xRes;
    yResolution = yRes;
}

void array2D::setValue(int x, int y, float val) { xtable[y][x] = val; }

float array2D::getValue(int x, int y) { return xtable[y][x]; }

array2D::~array2D() {
    for (int i = 0; i < yRes; i++) {
        delete[] xtable[i];
    }
    delete[] xtable;
}

PGMImage::PGMImage(int xResolution, int yResolution, string imageFilename)
    : array2D(xResolution, yResolution) {
    filename = imageFilename;
}
void PGMImage::getResolution(int& xResolution, int& yResolution) {
    array2D::getSize(xResolution, yResolution);
}
void PGMImage::setPixel(int x, int y, float val) { array2D::setValue(x, y, val);  }
float PGMImage::getPixel(int x, int y) { return array2D::getValue(x, y); }
void PGMImage::writeFile() {
    ofstream pgmFile(filename);
    pgmFile << "P2" << endl;
    pgmFile << xRes << " " << yRes << endl;
    pgmFile << 255 << endl;

    for (int i = 0; i < yRes; i++) {
        for (int j = 0; j < xRes; j++) {
            pgmFile << xtable[i][j] << " ";
        }
        pgmFile << endl;
    }
    pgmFile.close();
}

int main(){
    PGMImage *img = new PGMImage(320,240,"test.pgm");
    int xRes, yRes;
    img->getResolution(xRes,yRes);

    for(int i=0;i < yRes;i++){
        for(int j=0;j < xRes;j++){
            img->setPixel(j,i,100);
        }
    }
    img->writeFile();
    delete img;
    return 0;
}