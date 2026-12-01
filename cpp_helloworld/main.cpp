#include <iostream>
#include <vector>

// function which takes an int and returns double that value
double doubleValue(int value) { return static_cast<double>(value); }
// function which takes a vector of ints and returns a vector of doubles
std::vector<double> doubleValues(const std::vector<int>& values)
{
    std::vector<double> result;
    for (int value : values)
    {
        result.push_back(value);
    }
    return result;  // returns an empty vector as it is not implemented yet
}

// function which takes vector<int> and prints each int to stdout
void printValues(const std::vector<int>& values)
{
    // print each value:
    for (int value : values)
    {
        std::cout << value << " ";
    }
    std::cout << std::endl;  // print a newline at the end of the vector contents
}

// function which takes istream& and parses list of ints into vector
std::vector<int> parseValues(std::istream& is)
{
    std::vector<int> values;
    int value;
    while (is >> value)
    {
        values.push_back(value);
        if (is.peek() == '\n')
        {  // if next character is a newline, break
            break;
        }
    }
    // strip any even values before returning
    
    return values;  // returns vector of parsed ints
}

int main()
{
    std::vector<int> numbers = { 1, 2, 3, 4, 5 };
    std::cout << "Vector contents: ";
    for (int num : numbers)
    {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    return 0;
}