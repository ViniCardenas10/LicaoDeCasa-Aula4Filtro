#include <opencv2/opencv.hpp>
#include <iostream>
#include <float.h>
using namespace std;
using namespace cv;
void erro(string s1 = "")
{
    cerr << s1 << endl;
    exit(1);
}
Mat_<float> filtro2d(Mat_<float> ent, Mat_<float> ker, int borderType = BORDER_DEFAULT)
{
    Mat_<float> sai;
    filter2D(ent, sai, -1, ker, Point(-1, -1), 0.0, borderType);
    return sai;
}
Mat_<Vec3f> filtro2d(Mat_<Vec3f> ent, Mat_<float> ker, int borderType = BORDER_DEFAULT)
{
    Mat_<Vec3f> sai;
    filter2D(ent, sai, -1, ker, Point(-1, -1), 0.0, borderType);
    return sai;
}
Mat_<float> dcReject(Mat_<float> a)
{ // Elimina nivel DC (subtrai media)
    Mat_<float> b = a - mean(a)[0];
    return b;
}
Mat_<float> dcReject(Mat_<float> a, float dontcare)
{
    // Elimina nivel DC (subtrai media) com dontcare
    Mat_<uchar> naodontcare = (a != dontcare);
    Mat_<uchar> simdontcare = (a == dontcare);
    Scalar media = mean(a, naodontcare);
    Mat_<float> b = a.clone();
    subtract(b, media[0], b, naodontcare);
    subtract(b, dontcare, b, simdontcare);
    return b;
}
Mat_<float> somaAbsDois(Mat_<float> a)
{ // Faz somatoria absoluta da imagem dar dois
    double soma = sum(abs(a))[0];
    Mat_<float> b = a / (soma / 2.0);
    return b;
}
Mat_<float> matchTemplateSame(Mat_<float> a, Mat_<float> q, int method,
                              float backg = 0.0)
{
    Mat_<float> p{a.size(), backg};
    Rect rect{(q.cols - 1) / 2, (q.rows - 1) / 2, a.cols - q.cols + 1, a.rows - q.rows + 1};
    Mat_<float> roi{p, rect};
    matchTemplate(a, q, roi, method);
    return p;
}