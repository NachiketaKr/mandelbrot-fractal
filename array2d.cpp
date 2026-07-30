#include <iostream>
using namespace std;

class array2D {
  protected:
    float** xtable;
    int xRes, yRes;

  public:
    array2D(int xResolution, int yResolution) {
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

    void getSize(int& xResolution, int& yResolution) {
        xResolution = xRes;
        yResolution = yRes;
    }

    void setValue(int x, int y, float val) { xtable[y][x] = val; }

    float getValue(int x, int y) { return xtable[y][x]; }
    ~array2D() {
        for (int i = 0; i < yRes; i++) {
            delete[] xtable[i];
        }
        delete[] xtable;
    }
};

int main() {
    array2D* a = new array2D(320, 240);
    int xRes, yRes;
    a->getSize(xRes, yRes);

    // NOTE the j,i ordering below (twice), since we specify coords as (x,y)
    // [not (y,x)]
    for (int i = 0; i < yRes; i++) {
        for (int j = 0; j < xRes; j++) {
            a->setValue(j, i, 100); // constant value of 100 at all locations
        }
    }
    for (int i = 0; i < yRes; i++) {
        for (int j = 0; j < xRes; j++) {
            cout << a->getValue(j, i) << " ";
        }
        cout << endl;
    }

    delete a;
    return 0;
}
