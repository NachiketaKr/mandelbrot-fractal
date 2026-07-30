#include "mandelbrot_deepzoom.h"
#include <cmath>
#include <string>
#include <fstream>
#include <iostream>
using namespace std;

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
ComplexNumber::ComplexNumber() {
    real = 0;
    imag = 0;
}

ComplexNumber::ComplexNumber(double i, double j) {
    real = i;
    imag = j;
}
ComplexNumber ComplexNumber::add(ComplexNumber c2) {
    return ComplexNumber(this->real + c2.real, this->imag + c2.imag);
}
ComplexNumber ComplexNumber::squared() {
    return ComplexNumber(real * real - imag * imag, 2 * real * imag);
}
double ComplexNumber::abs() { return sqrt(real * real + imag * imag); }
void ComplexNumber::prt() { cout << real << " + " << imag << "i" << endl; }

int main() {
    // ComplexNumber c1(3,4), c2(-2,1);
    // ComplexNumber c3 = c1.squared(), c4 = c3.add(c2);
    PGMImage* img = new PGMImage(1000, 1000, "fractalEC1.pgm");
    int xRes, yRes;
    img->getResolution(xRes, yRes);
    double cxmin = -0.75, cxmax = -0.748;
    double cymin = 0.1, cymax = 0.102;
    for (int y = 0; y < yRes; y++) {
        for (int x = 0; x < xRes; x++) {
            double c_real = cxmin + (double)x / (xRes - 1) * (cxmax - cxmin);
            double c_imag = cymin + (double)y / (yRes - 1) * (cymax - cymin);
            ComplexNumber c(c_real, c_imag);
            ComplexNumber z(0, 0);
            int maxIter = 700;
            int iter = 0;
            double magnitude = z.abs();
            while (iter < maxIter && magnitude < 2) {
                z = z.squared().add(c);
                iter++;
                magnitude=z.abs();
            }
            if (z.abs() >= 2) {
                img->setPixel(x, y, iter);
            } else {
                img->setPixel(x, y, 0);
            }
        }
    }
    img->writeFile();
    delete img;
    return 0;
}