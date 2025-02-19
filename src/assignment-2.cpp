// Written by: Aleksandar Taragoshev
// Student ID: 10630459
// PHYS30762 Programming in C++
// Assignment 2

// Program to compute mean, standard deviation and standard
// error of the a set of book prices. Data is read from file

#include<iostream>
#include<iomanip>
#include<fstream>
#include<cmath>
#include<vector>
#include<string>
#include<sstream>

// Functions to compute mean, standard deviation or for other tasks.

double mean_price(const std::vector<double>& price_of_book,
                                         int number_of_books)
{
  //Take number of books from price vector
  double sum_mean=0;
  
  for(int i=0; i < number_of_books; i++) 

    sum_mean += price_of_book[i];
    
  return sum_mean / number_of_books;
}

double standard_deviation(const std::vector<double>& price_of_book,
                                                 int number_of_books,
                                                 double mean)
{
  double sum_standard_deviation=0;

  for(int i=0; i < number_of_books; i++)

    sum_standard_deviation += pow((price_of_book[i] - mean), 2);

  return sqrt(1 / (number_of_books - 1) * sum_standard_deviation);
}

double standard_error(double standard_deviation,
                      int number_of_books)
{
  return standard_deviation / sqrt(number_of_books);
}

std::ifstream file_validation(const std::string& file_name)
{
  std::ifstream file(file_name);
  
  //Checks if the file can be opened
  if(!file.good())
  {
    std::cerr<<"ERROR: Cannot open file.";
    return std::ifstream();
  }

  //Checks if the file can be read
  if(file.fail())
  {
    std::cerr<<"Read Error: File cannot be read.";
    return std::ifstream();
  }
  return file;
}

bool find_price(const std::string& full_string)
{
  std::istringstream iss(full_string);
  double price;
  return iss>>price>>std::ws && iss.eof();
}

void parse_lines(const std::string& line,
               std::vector<double>& price,
               std::vector<std::string>& field,
               std::vector<std::string>& author,
               std::vector<std::string>& title)
{
  std::istringstream iss(line);
  std::string segment;

  int column = 0;

  while (iss >> segment)
  {
    if (find_price(segment))
    {
      price.push_back(std::stod(segment));
    }
    else
    {
      switch (column)
      {
        case 0:
          field.push_back(segment);
          break;
        case 1:
          author.push_back(segment);
          break;
        case 2:
          title.push_back(segment);
          break;
      }
    }
  }
}
//Main program

int main()
{
  // Datafile variables
  std::vector<double> price;
  std::vector<std::string> field;
  std::vector<std::string> author;
  std::vector<std::string> title;

  // Assign filename
  std::string books_data{"books_data.dat"};
  
  std::ifstream books_list = file_validation(books_data);
  if (!books_list.is_open()) return 1; // Exit if the file cannot be opened or read
  
  std::vector<std::string> lines;

  std::string line;

//Close file when it has finished reading
  while (std::getline(books_list, line))
  {
    lines.push_back(line);
  }
  //for (const auto& line : lines)
  //{
  //  std::cout << line << std::endl;
  //}

  books_list.close();
// NEED TO MAKE A FUNCTION THAT PARSES DATA, TWO SETS OF VECTORS ONE FOR PRICE ONE FOR REST
    return 0;
}
