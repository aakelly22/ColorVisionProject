#ifndef COLORFUNCS_H
#define COLORFUNCS_H

struct Color{
  int r;
  int g;
  int b;
};

struct Result{
  std::string type;
  Color colors[2];
  std::vector<int> score;
};

bool ColorAccepted(Color color);
void GetColors(Color colors[2]);
std::string GetType(int);
void ScoreResults(int);
// Result GetResult(int, int, Color colors[2]);
int DeuteranopiaComparison(Color colors[2]);
int TritanopiaComparison(Color colors[2]);
int ProtanopiaComparison(Color colors[2]);
void CompareAll(int, int, int);
float Sqr(float);

#endif