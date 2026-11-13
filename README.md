# Color Distinguishability Reference for Color Blindness

## Description

**version 2.0**

This program checks how distinguishable two colors are from each other. You choose the color blindness type as well as the colors.
At the end the results will be output to results.txt.


## Developer

Aidan Kelly

## Example

To run the program, type a number 1-4 to pick a type of blindness. After, input two rgb colors and the results will be outputted.
Once you end the program a file named results.txt will hold all the results.

```
g++ --std=c++11 *.cpp -o cvp
./cvp
```

Here is an example of the program running:

```
Hi there! this program lets you check how distinguishable two colors are for some types of colorblindness!
Start by selecting a type of color blindness.
Input the number associated with the type and hit enter.

Deuteranopia:   1
Tritanopia:     2
Protanopia:     3

For all types tested together:  4
End Program:    0
1
You chose Deuteranopia!
Input two colors to start the distinguishability check!


Input the colors by RGB values, Ex: 255 0 0

First color:
42 190 87
Thank you, this color is accepted.

Second color:
0 98 212
Thank you, now initiating calculation.
Your colors are: 42 190 87 and: 0 98 212


All done! Distinguishability scores range from 0-500

Visibility score: 212 (Very High).





Input the number associated with the type and hit enter.

Deuteranopia:   1
Tritanopia:     2
Protanopia:     3

For all types tested together:  4
End Program:    0
3
You chose Protanopia!
Input two colors to start the distinguishability check!


Input the colors by RGB values, Ex: 255 0 0

First color:
200 10 50
Thank you, this color is accepted.

Second color:
20 89 11
Thank you, now initiating calculation.
Your colors are: 200 10 50 and: 20 89 11


All done! Distinguishability scores range from 0-500

Visibility score: 109 (High).





Input the number associated with the type and hit enter.

Deuteranopia:   1
Tritanopia:     2
Protanopia:     3

For all types tested together:  4
End Program:    0
0
```

##Color Result Formulas

**Deuteranopia**

To start we need to convert the rgb values to account for the red green blindness due to deuteranopes missing a green cone.

float aRConverted = (aR * 0.290) + (aG * 0.710); //Values come from how light is percieved and how much comes from each color.
float aGConverted = aRConverted;
float bRConverted = (bR * 0.290) + (bG * 0.710); //a vs b is to get different values for each of the 2 colors.
float bGConverted = bRConverted;

Here we convert the R value to equal a new value that mixes the red and green.
For the G we make it the same as the R because the blindness makes the two indistinguishable.
Then we leave the blue how it was.



Next we need to convert the colors to LAB to check for light intensity compared with color intensity.
With deuteranopia we are specifically checking for light intensty and yellow-blue intesity.

Light intensity

The different colors give off different amounts of light so we build a light intensity value based on how much of each RGB there is.
float aLIntensity = ((aRConverted * 0.2126) + (aGConverted * 0.7152) + (aB * 0.0722));
float bLIntensity = ((bRConverted * 0.2126) + (bGConverted * 0.7152) + (bB * 0.0722));

Now, we compare the intensities to get one intensity value for how distinguishable the colors are.
float lIntensity = std::sqrt(Sqr(aLIntensity - bLIntensity));


Color intensity

To get the color intensity for deuteranopes we need to find the intensity of primarily the blues and yellows.
float aBIntensity = aB - ((aRConverted + aGConverted) / 2.0);
float bBIntensity = bB - ((bRConverted + bGConverted) / 2.0);

Now we get the absolute value for the intensity distance between both colors -- just like with the L value.
float bIntensity = std::sqrt(Sqr(aBIntensity-bBIntensity));


Final score

After the LAB conversion - we compare intensities and score visibility.
We put the intensities together for a value of percieved visibilty.
Squaring here not only gets the absolute value, but it also exponentially favors higher numbers.

int score = std::sqrt(Sqr(lIntensity) + Sqr(bIntensity));

scores should range from 0 (same color) to 500 (vibrant blue vs yellow)
scores under 100 mean the colors are hard to tell apart.
scores above 200 means the colors are distinguishable.









**Protanopia**

Protanopia is also a red green colorblindness so the formula is nearly identical to Deuteranopia.
However with Protanopia people are missing their red cone rather than green cone.
This means that the initial rgb conversion is different as people with Protanopia percieve light differently.
The green light is more intense and the red is less intense.

Convert RGB
float aRConverted = (aR * 0.080) + (aG * 0.920); 
float aGConverted = aRConverted;

float bRConverted = (bR * 0.080) + (bG * 0.920);
float bGConverted = bRConverted;


Light intensity
float aLIntensity = ((aRConverted * 0.2126) + (aGConverted * 0.7152) + (aB * 0.0722));
float bLIntensity = ((bRConverted * 0.2126) + (bGConverted * 0.7152) + (bB * 0.0722));

float lIntensity = std::sqrt(Sqr(aLIntensity - bLIntensity));


Color intensity
float aBIntensity = aB - ((aRConverted + aGConverted) / 2.0);
float bBIntensity = bB - ((bRConverted + bGConverted) / 2.0);

float bIntensity = std::sqrt(Sqr(aBIntensity-bBIntensity));


Score
int score = std::sqrt(Sqr(lIntensity) + Sqr(bIntensity));









**Tritanopia**

We use the same formula but this time we account for the blue-yellow blindness that people with Tritanopia have.
Make rgb colors more like what a tritanope would see by making the blue and yellow channel based solely off light given off by red and green.
The blue cone is missing but it still takes in light. To account for that we set the B value to a diluted mixed version of the red and green.
float aBConverted = (aR + 0.5) + (aG * 0.5);
float bBConverted = (bR + 0.5) + (bG * 0.5);


Light intensity
float aLIntensity = ((aR * 0.2126) + (aG * 0.7152) + (aBConverted * 0.0722));
float bLIntensity = ((bR * 0.2126) + (bG * 0.7152) + (bBConverted * 0.0722));
float lIntensity = std::sqrt(Sqr(aLIntensity - bLIntensity));


Color intensity
This time there is an emphasis on the green vs red intensity as the blue cone is colorblind.
float aAIntensity = aR - (aG+ aBConverted) / 2;
float bAIntensity = bR - (bG+ bBConverted) / 2;
float aIntensity = std::sqrt(Sqr(aAIntensity-bAIntensity));


Score
int score = std::sqrt(Sqr(lIntensity) + Sqr(aIntensity));

return score;




