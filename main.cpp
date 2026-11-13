#include<iostream>
#include<string>
#include<vector>
#include<iterator> //Array size
#include<cmath> //math functions like sqrt()
#include<limits> //for numeric limits which helps clean up the input stream
#include<fstream>
#include "ColorFuncs.h" //personal functions for color comparisons and such



//variable for whether or not we continue
int main()
{
    Color colors[2] = {}; //Store colors
    std::vector<Result> results; //Store results
    std::ofstream oFS; //Filestream to output results to
    oFS.open("results.txt"); //Open results output file

    //START PROGRAM
    std::cout << "Hi there! this program lets you check how distinguishable two colors are for some types of colorblindness!\n" 
    << "Start by selecting a type of color blindness.\n";
    bool playing = true;
    do
    {
      //Ask for input
      std::cout << "Input the number associated with the type and hit enter.\n\n";
      std::cout << "Deuteranopia:\t1\nTritanopia:\t2\nProtanopia:\t3\n\nFor all types tested together:\t4\nEnd Program:\t0\n";
      

      //get the colorfblindness type
      int type;
      std::cin >> type;


      //Check if user wants to end program
      if (type == 0)
      {
        playing = false;
        break;
      }


      //Run test based on type
      switch (type)
      {
          case 1: //Deuteranopia
          {
              //Intro
              std::cout << "You chose Deuteranopia!\nInput two colors to start the distinguishability check!\n";
              
              //Calculate
              GetColors(colors);
              int score = DeuteranopiaComparison(colors);
              
              //Tried function but there is some glitch
              // results.push_back(GetResult(type, score, colors));
              //Store result
              Result result;

              result.type = GetType(type);
              result.score.push_back(score);
              if (std::size(colors) > 0) //null check
              {
                for (int i = 0; i < std::size(colors); i++) //Put each color into results
                {
                  result.colors[i] = colors[i];
                }
              }
              results.push_back(result);


              //Output
              ScoreResults(score);
              
              break;
          }
          case 2:
          {
              //Intro
              std::cout << "You chose Tritanopia!\nInput two colors to start the distinguishability check!\n";
              
              //Calculate
              GetColors(colors);
              int score = TritanopiaComparison(colors);

              //Store result
              Result result;

              result.type = GetType(type);
              result.score.push_back(score);
              if (std::size(colors) > 0) //null check
              {
                for (int i = 0; i < std::size(colors); i++) //Put each color into results
                {
                  result.colors[i] = colors[i];
                }
              }
              results.push_back(result);

              //Output
              ScoreResults(score);

              break;         
          }
          case 3:
          {
              //Intro
              std::cout << "You chose Protanopia!\nInput two colors to start the distinguishability check!\n";
              
              //Calculate
              GetColors(colors);
              int score = ProtanopiaComparison(colors);
              
              //Store result
              Result result;

              result.type = GetType(type);
              result.score.push_back(score);
              if (std::size(colors) > 0) //null check
              {
                for (int i = 0; i < std::size(colors); i++) //Put each color into results
                {
                  result.colors[i] = colors[i];
                }
              }
              results.push_back(result);

              //Output
              ScoreResults(score);

              break; 
          }
          case 4:
          {
              //Intro
              std::cout << "You chose All! This will check if your colors pass each type\nInput two colors to start the distinguishability check!\n";
              
              //Calculate
              GetColors(colors);
              int dScore = DeuteranopiaComparison(colors);
              int tScore = TritanopiaComparison(colors);
              int pScore = ProtanopiaComparison(colors);
              
              //Store Result
              Result result;

              result.type = GetType(type);

              result.score.push_back(dScore);
              result.score.push_back(tScore);
              result.score.push_back(pScore);

              if (std::size(colors) > 0) //null check
              {
                for (int i = 0; i < std::size(colors); i++) //Put each color into results
                {
                  result.colors[i] = colors[i];
                }
              }

              results.push_back(result);

              //Output
              CompareAll(dScore, tScore, pScore);

              break;
          }
          default:
          {
              //Ignore invalid input
              std::cin.clear();
              std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
              
              std::cout << "Invalid Input. Type 1-4 to get started\n\n\n"; 
              break;
          }
      }//SWITCH END

      // if (oFS.is_open() && resultT >= 0) //Add to results file
      // {
      //   oFS << resultT << "\n";
      //   resultT = -1;
      // }
    } while (playing == true);
    


    //Write to file
    if (oFS.is_open()) //closed file check
    {
      if (results.size() > 0) //null check
      {
        for (Result result: results) //Put each result in file
        {
          //type
          oFS << "Type: " << result.type << '\n';

          //colors
          if (std::size(colors) > 0) //null check
          {
            oFS << "Colors: ";
            for (int i = 0; i < std::size(colors); i++)
            {
              oFS << result.colors[i].r << ' ' << result.colors[i].g << ' ' << result.colors[i].b << "\t\t";
            }
            oFS << '\n';
          }

          //Score
          if (result.score.size() > 0) //Check if null
          {
            bool multiple;
            if (result.score.size() > 1)//multiple scores
            {
              multiple = true;
            }
            else{
              multiple = false;
            }

            oFS << "Score: ";
            if (multiple)
            {
              for (int i = 0; i < result.score.size(); i++)
              {
                oFS << GetType(i+1) << ": " << result.score[i] << "\t\t"; //Get type will turn the number into a blindness type
              }
            }
            else{
              oFS << result.score[0];
            }
            oFS << "\n\n";
          }
        }
      }
    }


    if (oFS.is_open())//Close results file
    {
      oFS.close();
    }


    return 0;
}
