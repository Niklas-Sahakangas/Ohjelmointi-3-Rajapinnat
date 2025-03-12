#include <iostream>
#include <vector>

using namespace std;

// Splits the given string into several strings, by using the given delimiter
// as a separator.
// Returns the splitted string as a vector such that each string part is an
// element of the vector.
// User can specify if empty parts will be ignored or not.
vector<string> split(const string& str, const char delimiter,
                     bool ignore_empty = false)
{
    vector<string> result;
    string tmp = str;

    while(tmp.find(delimiter) != string::npos)
    {
        string word = tmp.substr(0, tmp.find(delimiter));
        tmp = tmp.substr(tmp.find(delimiter) + 1, tmp.size());
        if(not (ignore_empty and word.empty()))
        {
            result.push_back(word);
        }

    }
    if(not (ignore_empty and tmp.empty()))
    {
        result.push_back(tmp);
    }
    return result;
}


double mean(const string& input)  // Don't change the function definition!
{
    // TODO: Write mean function code here.
    // Must throw invalid_argument and domain_error on applicaple errors

    vector <string> numbers = split(input,' ', true);

    if (numbers.empty()){
        throw domain_error("domain_error: No numbers");
    }

    double number = 0.0;
    double count = 0.0;

    for (const string &numb : numbers){

        try {
            number += stod(numb);
            count += 1.0;

        }  catch (const invalid_argument&) {
            throw invalid_argument("invalid_argument: stod");
        }
    }
    if (count == 0) {
        throw domain_error("domain_error: No valid numbers");
    }
    return number/count;
}


// Don't remove! Needed for tests.
#ifndef MEAN_TEST
// Don't remove! Needed for tests.
// Main function
int main()
{
    // TODO: Write main function code here
    //       (including try-catch block to catch the thrown exceptions)
    string input;
    cout << "Enter numbers: ";
    getline(cin, input);

    try {
        double avg = mean(input);
        cout << "Mean: " << avg << endl;
    }
    catch (const invalid_argument& e)
    {
        cout << e.what() << endl;
    }
    catch(const domain_error& e)
    {
        cout << e.what() <<endl;
    }

    return 0;
}
// Don't remove! Needed for tests.
#endif // MEAN_TEST
// Don't remove! Needed for tests.
