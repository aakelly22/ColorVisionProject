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

              //store result
              Result result(type, score, colors);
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
              Result result(type, score, colors);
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
              Result result(type, score, colors);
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
              Result result(type, dScore, tScore, pScore, colors);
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
      }
    } while (playing == true);
    


    //Write to file
    if (oFS.is_open()) //closed file check
    {
      if (results.size() > 0) //null check
      {
        for (Result result: results) //Put each result in file
        {
          //type
          oFS << "Type: " << result.GetType() << '\n';

          //colors
          if (std::size(colors) > 0) //null check
          {
            oFS << "Colors: ";
            for (int i = 0; i < std::size(colors); i++)
            {
              oFS << result.GetColor(i).r << ' ' << result.GetColor(i).g << ' ' << result.GetColor(i).b << "\t\t";
            }
            oFS << '\n';
          }

          //Score
          if (result.GetScores().size() > 0) //Check if null
          {
            bool multiple;
            if (result.GetScores().size() > 1)//multiple scores
            {
              multiple = true;
            }
            else{
              multiple = false;
            }

            oFS << "Score: ";
            if (multiple)
            {
              for (int i = 0; i < result.GetScores().size(); i++)
              {
                oFS << GetBlindnessType(i+1) << ": " << result.GetScores()[i] << "\t\t"; //Get type will turn the number into a blindness type
              }
            }
            else{
              oFS << result.GetScores()[0];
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
