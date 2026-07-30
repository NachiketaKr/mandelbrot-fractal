#include<iostream>
using namespace std;

class array2D {
    protected:
        float** xtable;
        int xRes, yRes;

    public:
        array2D(int xResolution, int yResolution);

        void getSize(int& xResolution, int& yResolution);

        void setValue(int x, int y, float val);

        float getValue(int x, int y);
        ~array2D();
};

class PGMImage : public array2D {
protected:
    string filename;

public:
    PGMImage(int xResolution, int yResolution, string imageFilename);
    void getResolution(int& xResolution, int& yResolution);
    void setPixel(int x, int y, float val);
    float getPixel(int x, int y);
    void writeFile();
};

class ComplexNumber{
    private:
        double real, imag;

    public:
        ComplexNumber();
        ComplexNumber(double i, double j);

        ComplexNumber add(ComplexNumber c2);

        ComplexNumber squared();

        double abs();
        
        void prt();
};