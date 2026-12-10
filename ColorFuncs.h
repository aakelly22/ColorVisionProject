#ifndef COLORFUNCS_H
#define COLORFUNCS_H

struct Color{
  int r;
  int g;
  int b;
};

class Result{
  private:
  std::string type;
  Color colors[2];
  std::vector<int> score;

  public:
  Result(int p_type, int p_score, Color (&p_colors)[2]);
  Result(int p_type, int p_score, int d_score, int t_score, Color (&p_colors)[2]);
  //setters
  void SetType(std::string p_type) { type = p_type; }
  void SetColor(Color p_color, int p_idx) { colors[p_idx] = p_color; }
  void SetScore(int p_score) { score.push_back(p_score); }
  //getters
  std::string GetType() { return type; }
  Color GetColor(int p_idx) { return colors[p_idx]; }
  std::vector<int> GetScores() { return score; }
   
};

bool ColorAccepted(Color color);
void GetColors(Color colors[2]);
std::string GetBlindnessType(int);
void ScoreResults(int);
int DeuteranopiaComparison(Color colors[2]);
int TritanopiaComparison(Color colors[2]);
int ProtanopiaComparison(Color colors[2]);
void CompareAll(int, int, int);
float Sqr(float);


#endif