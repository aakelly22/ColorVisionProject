#include<iostream>
#include<vector>
#include<string>
#include<cmath>
#include<iterator> //Array size
#include "ColorFuncs.h"


Result::Result(int p_type, int p_score, Color (&p_colors)[2])
{
  SetType(GetBlindnessType(p_type));
  SetScore(p_score);
  if (std::size(p_colors) > 0) //null check
  {
    for (int i = 0; i < std::size(p_colors); i++) //Put each color into results
    {
      SetColor(p_colors[i], i);
    }
  }
}

Result::Result(int p_type, int p_score, int d_score, int t_score, Color (&p_colors)[2])
{
  SetType(GetBlindnessType(p_type));
  SetScore(p_score);
  SetScore(d_score);
  SetScore(t_score);
  if (std::size(p_colors) > 0) //null check
  {
    for (int i = 0; i < std::size(p_colors); i++) //Put each color into results
    {
      SetColor(p_colors[i], i);
    }
  }
}




///Check for if inputted rgb values are valid
bool ColorAccepted(Color color)
{
    if ((0 <= color.r && color.r <= 255) && (0 <= color.g && color.g <= 255) && (0 <= color.b && color.b <= 255))
    {
        return true;
    }
    else
    {
        return false;
    }
}


///Ask for colors and store them
void GetColors(Color colors[2])
{
    //ask for first color
    std::cout << "\n\nInput the colors by RGB values, Ex: 255 0 0\n\n"
    << "First color:\n";

    //first color
    bool firstColor = false;
    while (!firstColor)
    {
        std::cin >> colors[0].r >> colors[0].g >> colors[0].b;
        if (ColorAccepted(colors[0]))
        {
            std::cout << "Thank you, this color is accepted.\n\nSecond color:\n"; //Ask for second color
            firstColor = true;
        }
        else
        {
            std::cout << "The color was input incorrectly, please try again.\n"
            << "Remember type the color out by its three rgb values. Put a space between each number, then hit enter.\n";
        }
    }

    //second color
    bool secondColor = false;
    while (!secondColor)
    {
        std::cin >> colors[1].r >> colors[1].g >> colors[1].b;
        if (ColorAccepted(colors[1])) //Make sure color is input correctly
        {
            std::cout << "Thank you, now initiating calculation.\n";
            secondColor = true;
        }
        else
        {
            std::cout << "The color was input incorrectly, please try again.\n"
            << "Remember type the color out by its three rgb values. Put a space between each number, then hit enter.\n";
        }

    }
    std::cout << "Your colors are: " << colors[0].r << ' ' << colors[0].g << ' ' << colors[0].b << " and: " << colors[1].r << ' ' << colors[1].g << ' ' << colors[1].b << "\n";
}


///Return the string of the color blindness type based on user inputted number
std::string GetBlindnessType(int x)
{
  std::string type;
  if (x >= 1 && x <= 4) //Make sure valid parameter (1-4) is user entered type
  {
    switch (x){
      case 1:
        type = "Deuteranopia";
        break;
      case 2:
        type = "Tritanopia";
        break;
      case 3:
        type = "Protanopia";
        break;
      case 4:
        type = "All";
        break;
      default:
        type = "ERROR";
        break;
    }
  }
  return type;
}


///Output the score and what it means
void ScoreResults(int score)
{
  std::cout << "\n\nAll done! Distinguishability scores range from 0-500\n\n";
  if (score < 100)
  {
      std::cout << "Visibility score: " << score << " (Low).\n\n\n\n\n\n";
  }
  else if (score < 200)
  {
      std::cout << "Visibility score: " << score << " (High).\n\n\n\n\n\n";
  }
  else
  {
      std::cout << "Visibility score: " << score <<" (Very High).\n\n\n\n\n\n";
  }
}



///Squares a number
float Sqr(float x)
{
    return x * x;
}
//COLOR COMPARISONS





///Convert rgb to account for red green blindness with green cone missing
///Convert colors to LAB by finding the light intensity and color intensity
///Compare absolute values for a final score result that is returned.
//More info in Readme
int DeuteranopiaComparison(Color colors[2])
{

    //RGB Convert
    float aRConverted = (colors[0].r * 0.290) + (colors[0].g * 0.710); 
    float aGConverted = aRConverted;

    float bRConverted = (colors[1].r * 0.290) + (colors[1].g * 0.710);
    float bGConverted = bRConverted;

    //Light Intensity
    float aLIntensity = ((aRConverted * 0.2126) + (aGConverted * 0.7152) + (colors[0].b * 0.0722));
    float bLIntensity = ((bRConverted * 0.2126) + (bGConverted * 0.7152) + (colors[1].b * 0.0722));
    float lIntensity = std::sqrt(Sqr(aLIntensity - bLIntensity));

    //Color Intensity
    float aBIntensity = colors[0].b - ((aRConverted + aGConverted) / 2.0);
    float bBIntensity = colors[1].b - ((bRConverted + bGConverted) / 2.0);
    float bIntensity = std::sqrt(Sqr(aBIntensity-bBIntensity));

    //Score
    int score = std::sqrt(Sqr(lIntensity) + Sqr(bIntensity));

    return score;
}




///Convert rgb to account for red green blindness with red cone missing
///Convert colors to LAB by finding the light intensity and color intensity
///Compare absolute values for a final score result that is returned.
//More info in Readme
int ProtanopiaComparison(Color colors[2])
{

    //RGB Convert
    float aRConverted = (colors[0].r * 0.080) + (colors[0].g * 0.920); 
    float aGConverted = aRConverted;

    float bRConverted = (colors[1].r * 0.080) + (colors[1].g * 0.920);
    float bGConverted = bRConverted;

    //Light Intensity
    float aLIntensity = ((aRConverted * 0.2126) + (aGConverted * 0.7152) + (colors[0].b * 0.0722));
    float bLIntensity = ((bRConverted * 0.2126) + (bGConverted * 0.7152) + (colors[1].b * 0.0722)); // get light value of both
    float lIntensity = std::sqrt(Sqr(aLIntensity - bLIntensity));

    //Color Intensity
    float aBIntensity = colors[0].b - ((aRConverted + aGConverted) / 2.0);
    float bBIntensity = colors[1].b - ((bRConverted + bGConverted) / 2.0);
    float bIntensity = std::sqrt(Sqr(aBIntensity-bBIntensity));

    //Score
    int score = std::sqrt(Sqr(lIntensity) + Sqr(bIntensity));

    return score;
}




///Convert rgb to account for blue yellow blindness with blue cone missing
///Convert colors to LAB by finding the light intensity and color intensity
///Compare absolute values for a final score result that is returned.
//More info in Readme
int TritanopiaComparison(Color colors[2])
{

    //RGB Convert
    float aBConverted = (colors[0].r + 0.5) + (colors[0].g * 0.5);
    float bBConverted = (colors[1].r + 0.5) + (colors[1].g * 0.5);


    //Light Intensity
    float aLIntensity = ((colors[0].r * 0.2126) + (colors[0].g * 0.7152) + (aBConverted * 0.0722));
    float bLIntensity = ((colors[1].r * 0.2126) + (colors[1].g * 0.7152) + (bBConverted * 0.0722));
    float lIntensity = std::sqrt(Sqr(aLIntensity - bLIntensity));


    //Color Intensity
    float aAIntensity = colors[0].r - (colors[0].g + aBConverted) / 2;
    float bAIntensity = colors[1].r - (colors[1].g + bBConverted) / 2;
    float aIntensity = std::sqrt(Sqr(aAIntensity-bAIntensity));


    //Score
    int score = std::sqrt(Sqr(lIntensity) + Sqr(aIntensity));

    return score;
}



///Output result of all three together
void CompareAll(int dScore, int tScore, int pScore)
{
    if ((dScore > 100) && (tScore > 100) && (pScore > 100))
    {
        std::cout << "\nComparison complete!\nThese colors are distinguisable between all the color blindnes types we tried.\n"
        << "People with Deuteranopia, Protanopia, and Tritanopia would be able to tell the difference between the colors.\n";
    }
    else
    {
        std::cout <<"\nComparison complete!\nThese colors are not easily distinguishable for every one the colorblindness types we tried.\n"
        << "It is hard to tell the difference for one of or all of Deuteranopia, Protanopia, and Tritanopia.\n";
    }
}