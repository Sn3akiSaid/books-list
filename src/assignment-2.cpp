// PHYS30762 Programming in C++
// Assignment 2

// Program to compute mean, standard deviation and standard
// error of the a set of book prices. Data is read from file

// Skeleton code - assessed components are missing

#include<iostream>
#include<iomanip>
#include<fstream>
#include<cmath>
#include<vector>
#include<string>
#include<sstream>

// Functions to compute mean, standard deviation or for other tasks.

// Main function
float mean_price(int number_of_books, float price_of_book)
{
  int i=0;
  float sum=0;
  for(i=1; i<=number_of_books, i++)
  
    sum += 1/number_of_books*(i);
  
}
//int stddv()
int main()
{
  // Define variables


  // Open file and perform error checks

  std::string books_data{"books_data.dat"};

  std::ifstream books_list(books_data);
  
  //Checks if the file can be opened
  if(!books_list.good())
  {
    std::cerr<<"ERROR: Cannot open file.";
    return(1);
  }

  //Checks if the file can be read
  if(books_list.fail())
  {
    std::cerr<<"Read Error: File cannot be read.";
    return(1);
  }

  //Close file when it has finished reading
  std::vector<std::string> lines;

  std::string line;

  while (std::getline(books_list, line))
  {
    lines.push_back(line);
  }
 
  books_list.close();

  // Print number of books requested
  // std::<<course_stream<<endl; // This line has a syntax error and is commented out

  // Compute mean, standard deviation and  standard error of mean for book prices

  // Free memory

  return 0;
}
