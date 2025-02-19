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

double standard_error(double standard_deviation, int number_of_books)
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
 
  books_list.close();
// NEED TO MAKE A FUNCTION THAT PARSES DATA, TWO SETS OF VECTORS ONE FOR PRICE ONE FOR REST
  int number_of_books=price.size();
  // Print number of books requested
  // std::<<course_stream<<endl; // This line has a syntax error and is commented out

  // Compute mean, standard deviation and  standard error of mean for book prices

  // Free memory

  return 0;
}
