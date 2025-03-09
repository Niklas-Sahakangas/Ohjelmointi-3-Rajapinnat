#include <iostream>
#include <vector>
#include <sstream>
#include <algorithm>


using namespace std;


double mediaani(vector <double> numerot){

    sort(numerot.begin(), numerot.end());

    int pituus = numerot.size();

    if (pituus % 2 == 0){
        return (numerot[pituus / 2 - 1] + numerot[pituus / 2])/2;
    }
    else{
        return numerot[pituus/2];
    }
}


int main()
{

    string syote;
    cout << "Enter numbers: ";
    getline(cin,syote);

    if (syote.empty()){
        cout << "No input" << endl;
        return EXIT_FAILURE;
    }

    istringstream tiedoston_luku_olio(syote);
    vector < double > numerot;
    double numero;
    while (tiedoston_luku_olio >> numero){
        numerot.push_back(numero);
    }

    if (not tiedoston_luku_olio.eof()){
        cout << "Not a double" << endl;
        return EXIT_FAILURE;
    }

    cout << "Median: " << mediaani(numerot) << endl;

    return 0;
}
