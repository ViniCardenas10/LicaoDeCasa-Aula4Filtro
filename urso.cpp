#include "procimagem.h"

int main()
{
  Mat_<float> a = imread("abrinq.pgm", 0);
  a = a / 255;
  Mat_<float> q = imread("qbrinq.pgm", 0);
  q = q / 255;
  Mat_<float> q2 = somaAbsDois(dcReject(q));
  Mat_<float> p2 = matchTemplateSame(a, q2, TM_CCOEFF_NORMED);
  imwrite("urso_ncc.pgm", 255 * p2);

  Mat_<Vec3f> d;
  cvtColor(a, d, COLOR_GRAY2BGR);
  for (int l = 0; l < a.rows; l++)
    for (int c = 0; c < a.cols; c++)
      if (abs(p2(l, c)) >= 0.8) // Alteracao necessaria - como os ursinhos inferiores tem cores opostas em p2 seu valor eh de -1 portanto o modulo eh necessario
        d(l, c) = Vec3f(0, 0, 1);
  imwrite("ocorrencia.png", 255 * d);
}
