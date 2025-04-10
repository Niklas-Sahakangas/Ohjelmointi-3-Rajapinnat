#include "shape.hh"
#include "circle.hh"
#include "rectangle.hh"
#include <iostream>
#include <fstream>
#include <vector>
#include <memory>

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

// Goes through the given vector of Shapes and prints each element
// (by calling their print functions).
void print_shapes(vector<shared_ptr<Shape>> shapes)
{
    int index = 1;
    for (const auto& shape : shapes) {
        shape->print(index);
        cout << endl;
        ++index;
    }

}

int main()
{
    cout << "Enter file name: ";
    string file_name = "";
    getline(cin, file_name);
    ifstream file(file_name);
    if(not file)
    {
        cout << "File not found" << endl;
        return EXIT_FAILURE;
    }
    cout << "" << endl;
    string line = "";

    vector<shared_ptr<Shape>> shapes;

    // Goes through the input file line by line and splits each line.
    // Based on the content of each line, creates either a Circle
    // or a Rectangle, and pushes the shape to the vector shapes.
    while(getline(file, line))
    {
        vector<string> parts = split(line, ' ', true);

        if (parts.size() < 2 || parts.size() > 3) {
            continue; // väärä määrä kenttiä, ohitetaan
        }

        char color_char = parts[0][0];
        shared_ptr<Shape> shape_ptr;

        if (parts.size() == 2) {
            // Circle
            double radius = stod(parts[1]);
            shapes.push_back(make_shared<Circle>(color_char, radius));
        } else if (parts.size() == 3) {
            // Rectangle
            double width = stod(parts[1]);
            double height = stod(parts[2]);
            shapes.push_back(make_shared<Rectangle>(color_char, width, height));
        }

    }
    print_shapes(shapes);
    return 0;
}
