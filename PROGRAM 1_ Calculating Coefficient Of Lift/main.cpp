#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>
using namespace std;


void readData(const string &fileName, vector<double> &flightPathAngle, vector<double> &coefficients);
double interpolation(double, const vector<double> &, const vector<double> &);
bool isOrdered(const vector<double> &flightPathAngle);
void reorder(vector<double> &flightPathAngle, vector<double> &coefficients);


int main(int argc, char *argv[]){
    string fileName;
    vector<double> flightPathAngle;
    vector<double> coefficients;
    double angleInput;
    double coefficient;
    string userInput;

    fileName = argv[1];

    // Reading the data from the file
    readData(fileName, flightPathAngle, coefficients);
    
    // -------------------------------------------------------------- DELETE LATER -------------------------
    // vector output checker
    // unsigned int i;
    // cout << "Before sorted" << endl;
    // for(i = 0; i < flightPathAngle.size(); i++){
        
    //     cout << "Angle: " << flightPathAngle.at(i) << " | ";
    //     cout << "Coefficients: " << coefficients.at(i) << endl;
    // }
    // cout << endl << endl;

    // // // Checking to see if the vector is ordered. 
    // cout << "Is Ordered value: " << isOrdered(flightPathAngle) << endl;
    if(!(isOrdered(flightPathAngle))){
        if(flightPathAngle.size() != 0){
            reorder(flightPathAngle, coefficients);
        }
    }
    
    // cout << "Is Ordered value: " << isOrdered(flightPathAngle) << endl;

    // // -------------------------------------------------------------- DELETE LATER -------------------------
    // // vector output checker
    
    // cout << endl << endl;
    // cout << "After sorted" << endl;
    // for(i = 0; i < flightPathAngle.size(); i++){
    //     cout << "Angle: " << flightPathAngle.at(i) << " | ";
    //     cout << "Coefficients: " << coefficients.at(i) << endl;
    // }

    // Asking the user for the angle, and then outputting the coefficient
    do{
        if(flightPathAngle.size() != 0){
            // check to make sure that the user inputs an angle double.
            // if they type a string or a char, etc. we should prompt them to ask again.
            cout << "Enter an angle: ";
            cin >> angleInput;
            cout << endl;
            
            coefficient = interpolation(angleInput, flightPathAngle, coefficients);

            cout << "The coefficient is: " << coefficient << endl;

            cout << "Would you like to enter another flight-path angle? (Yes/No): ";
            cin >> userInput;
            cout << endl;
        }
    }while(userInput != "No");
    
    return 0;
}

void readData(const string &fileName, vector<double> &flightPathAngle, vector<double> &coefficients){
    double angleInput;
    double coInput;
    ifstream fileInput;

    // We are opening the file that is given to us by the user.
    fileInput.open(fileName);
    
    // This will check if the file opened successfully. If it didn't, we will output an error message. 
    if(!(fileInput.is_open())){
        cout << "Error opening " << fileName << endl;
        exit(EXIT_FAILURE);
    }

    // This will iterate through the file that the user gave.
    // We will check the input. Because the inputs are ordered with flight angle, and then coefficient
    // we can check the angle first, then coeff as our condiiton to iterate through the entire loop.
    while(fileInput >> angleInput >> coInput){
        // This will append the values to their respective vectors.
        flightPathAngle.push_back(angleInput);
        coefficients.push_back(coInput);
    }
}

bool isOrdered(const vector<double> &flightPathAngle){
    unsigned int i;
    // how do I check if the vector is sorted in ascending order.
    // we should iterate through the 
    // 1 2 
    // first we are going to check the first index, and see if that index is less than the second one.
    // if it isn't, then that's how we know that the list is not sorted. 
    for(i = 1; i < flightPathAngle.size(); i++){
        if(flightPathAngle.at(i-1) > flightPathAngle.at(i)){
            return false;
        }
    }
    return true;

}

void reorder(vector<double> &flightPathAngle, vector<double> &coefficients){
    unsigned int i;
    unsigned int j;
    int indexSmallest;
    double temp1;
    double temp2;

    if(flightPathAngle.size() != 0){
        for(i = 0; i < flightPathAngle.size()-1; i++){
        indexSmallest = i;
        for(j = i + 1; j < flightPathAngle.size(); j++){
            if(flightPathAngle.at(j) < flightPathAngle.at(indexSmallest)){
                indexSmallest = j;
            }
        }

        temp1 = flightPathAngle.at(i);
        flightPathAngle.at(i) = flightPathAngle.at(indexSmallest);
        flightPathAngle.at(indexSmallest) = temp1;

        temp2 = coefficients.at(i);
        coefficients.at(i) = coefficients.at(indexSmallest);
        coefficients.at(indexSmallest) = temp2;
        }
    }
    
}

double interpolation(double angleInput, const vector<double> &flightPathAngle, const vector<double> &coefficients){
    double coefficientOutput;
    unsigned int i;
    double aAngle;
    double cAngle;
    double aCoefficient;
    double cCoefficient;

    // This checks to see if the user's angle is out of the range of the vectors
    if((angleInput > flightPathAngle.at(flightPathAngle.size()-1)) || angleInput < flightPathAngle.at(0)){
        cout << "Angle input is out of the range of the data" << endl;
        exit(EXIT_FAILURE);
    }

    // This will check the angle vector to see if the user's input is already there. 
    for(i = 0; i < flightPathAngle.size(); i++){
        if(flightPathAngle.at(i) == angleInput){
            return coefficients.at(i);
        }
    }

    // If the loop runs, and doesn't return anything, that means the angle does not exist within the vector.
    // We will need to use the formula.
    // we need to find the value that is greater than the userInput.
    // once we find that, we can just go back one index from this value to get the value that is one less than the user input
    // then we can use the formula.]
    // problem with for loop - it will still keep running even after we find the first value that is greater than angle input
    // a while loop might solve this because we could have the condition be the comparison.

    // angle input = 4
    // vector = {1, 2, 5, 6, 7}
    // for(i = 0; i < flightPathAngle.size(); i++){
    //     if(angleInput < flightPathAngle.at(i)){
    //         c = flightPathAngle.at(i);
    //         a = flightPathAngle.at(i-1);
    //     }
    // }

    int index = 0;
    while(angleInput > flightPathAngle.at(index)){
        index++;
    }
    cAngle = flightPathAngle.at(index);
    aAngle = flightPathAngle.at(index - 1);

    cCoefficient = coefficients.at(index);
    aCoefficient = coefficients.at(index - 1);


    coefficientOutput = aCoefficient + (angleInput - aAngle) / (cAngle - aAngle) * (cCoefficient - aCoefficient);

    return coefficientOutput;

}






/*
1. First ask user for the name of the file that contains the wind tunnel data. 
asking for user input, also using <fstrea> and file input.

2. open the file and read it, and store the double numbers in two same sized vectors. 
One vector stores the flight path angle, the other stores the coefficient of lift.

3. Ask the user for a flight path angle - just ask user for a double, and then check if that is within the 
bounds of the flight path data set. 
    - if that user given number is in the data set, return the corresponding number with it
    - if it is not explicitly stated in the data set, 
        - use the linear interpolation formula to compute the corresponding coefficient of lift and output it.
    

4. Ask the user if they want to input another flight-path angle, if they say yes, repeat steps 3 and 4 until they say NO.

MAKE SURE THE VECTORS ARE ORDERED. GOING TO HAVE TO USE SORTED ALGORITHM. 
    - going to have to change the flight path vector, and then when we change something in that vector, also change something in the corresponding vector
    in order to make sure that both vectors are still the same. 
    - need two separate sorting algorithms?
        - review sorting algorithms
        - separate function is made for sorting. 


Linear Interpolation formula:
b = user given flight path NOT in data set
f(b) = f(a) + ((b-a) / (c-a)) * (f(c) - f(a))

readData - passes in name of a file and two empty vectors (doubles) and stores in the first vector the flight-path angles and coeff of lift.
if file does not open properly, output error message and exit(EXIT_FAILURE) function.

interpolation - linear interpolation formula function - passes in the req flight path angle from the user, with the two vectors of data 
returns coeff of lift.
Calls this function only if the user's given number is not already in the flight path angle vector. 
    if it isnt, make sure it is within the bounds by checking if it is greater than and less than or equal to the highest/lowest (0 and size.()-1)

isOrdered - passes in the vector of flight path angles, returns true if it is in ascending order, otherwise returns false. BOOLEAN VALUES)

reorder - passes in both vectors of data and then reorders the data so that the flight path angles are in ascending order, while also changing the 
other vector to make sure that it is still the same with the old data. 


when given a user input that is not explictly stated in the vector, check the two numbers
that are nearest that user input, and then use those two numbers to find that middle point.

Flight path DNE = we calculate the coefficient using the closest values to the angle present in vector.

a < b < c such that |c-a| is mininmal - what does this mean?:
    find the closest points to b, which are a and c. The difference between them is 
    the most minimum difference. keep going to find the smallest difference.
    
Write this out in code:
First we are going to ask the user for the name of the file that contains the data. We will open the file, and we will check if it is opened. 
If it is not opened, we will return an EXIT_FAILURE and tell them that the file is not opened. 

if the file is open, we will then read the data into two parallel vectors. Because the file is set up as:
    flight path angle - coefficient
    we can take the input like this: fileInput >> flightPathAngle >> coefficient
    and then push back these two inputs into their respective vector.
    
    Next we will check to see if the data is sorted. We will call the isSorted function and then see if the vectors are sorted

    after that we will ask the user for a flight path angle.
        we will check if that flight path angle is in our vector. So we can iterate through our vector and check each element to see if it 
        exists. If it does exist within the vector, then we will output the coefficient in its respective index on the other vector. 

        if it doesn't, we will have to use the coefficient formula. 
            I need to find the values that are near the user's input in the angle vector to use the formula.
                I can use a for loop to iterate through the vector to see 


                user input 5
                vector < 1 2 4 7 8 9>
                check if 5 is greater than 1, it is, move onto next index
                check if 5 is greater than 2, it is, move onto next index
                check if 5 is greater than 4, it is, move onto next index
                check if 

                maybe we can just iterate through the vector, find the value that is greater than the user input. Once we 
                find that value that is greater than the user's input, we can then just use the index-1 to get the other index that is 
                closest to the user's input for the formula. 


            once we have a, b, and c. we can use the formula. 
            to find f(b): f(b) = f(a) + ((b - a)/(c - a))(f(c) - f(a))
                1. we will take f(a). the value that is less than b, we will go to the other vector, take f(a)'s value by checking its index. 
                2. we will then subtract b - a, a is just the angle value that we just found out by subtracting the index - 1 before.
                divide that by c, which is the value that is greater than b.
                3. then we will take f(c) - f(a), same general idea, looking at the respective index. 

                then we will calculate all of that, to ge the coefficient of lift.
                then we will output the coefficient of lift to the user. 

    Problems with code:
    - is Ordered is returning false when the values are in ascending order
    - is Ordered is returning true when the values are not in ascending order

    - Reorder doesn't work when only 1st 2 angles are out of order.
    - Reorder doesn't work with empty data.

    // if the vector is size 0, the program should recognize that, and not change anything. 
    // have a check in place to check the size of the vector. If the vector is emtpy, dont even run the reorder function at all. 
*/