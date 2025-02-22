// Written by: Aleksandar Taragoshev
// Student ID: 10630459
// PHYS30762 Programming in C++
// Assignment 2

// Program to compute mean, standard deviation and standard
// error of the a set of book prices. Data is read from file
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <algorithm>

struct Book
{
    double price;
    std::string subject;
    std::string author;
    std::string title;

    std::string to_string() const
    {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2);
        // Format to show the fields clearly
        oss << " | Subject: " << subject 
            << " | Price: £" << price
            << " | Author: " << author
            << " | Title: " << title;
        return oss.str();
    }
};

/// Utility: splits a string into columns by finding exactly 4 consecutive spaces.
std::vector<std::string> parse_data(const std::string& line)
{
    std::vector<std::string> columns;
    std::string delimiter = "    "; // Four literal spaces
    size_t start = 0;
    while (true)
    {
        size_t pos = line.find(delimiter, start);
        if (pos == std::string::npos)
        {
            // No more delimiters
            columns.push_back(line.substr(start));
            break;
        }
        columns.push_back(line.substr(start, pos - start));
        // Move past the 4-space delimiter
        start = pos + delimiter.size();
    }
    return columns;
}

std::vector<Book> read_file(const std::string& filename)
{
    std::ifstream file(filename);
    std::vector<Book> books;
    if (!file)
    {
        std::cerr << "ERROR: Cannot open file: " << filename << std::endl;
        return books;
    }

    std::string line;
    while (std::getline(file, line))
    {
        // Handle Windows line endings: remove trailing '\r'
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        // Split line into exactly 4 parts based on "    "
        std::vector<std::string> parts = parse_data(line);
        if (parts.size() != 4) {
            // If it's not exactly 4 parts, skip or handle the error
            std::cerr << "Line doesn't have 4 columns (split by 4 spaces): " << line << std::endl;
            continue;
        }

        Book book;
        // Convert the first part to double for price
        try
        {
            book.price = std::stod(parts[0]);
        } catch (const std::exception& e)

        {
            std::cerr << "Invalid price: " << parts[0] << " in line: " << line << std::endl;
            continue;
        }

        book.subject = parts[1];
        book.author  = parts[2];
        book.title   = parts[3];

        books.push_back(book);
    }
    return books;
}

// Sort books
void sort_books(std::vector<Book>& books)
{
  std::sort(books.begin(), books.end(), [](const Book& a, const Book& b)
  {
      return a.author < b.author;
  });
}

// Filter by subject
std::vector<Book> filter_books_by_subject(const std::vector<Book>& books, 
                                        const std::string& subject)
{
  std::vector<Book> filtered;
  for (auto &b : books)
  {
      if (b.subject == subject)
      {
          filtered.push_back(b);
      }
  }
  return filtered;
}


void print_books(const std::vector<Book>& books)
{
    for (auto &b : books)
    {
        std::cout << b.to_string() << std::endl;
    }
}
// Some example placeholders for your other functions...
// Stats functions
double mean_price(const std::vector<double>& price_of_book)
{
    double sum = 0.0;
    int number_of_books = price_of_book.size();

    for (double price : price_of_book)
        sum += price;

    return sum / number_of_books;
}

double standard_deviation(const std::vector<double>& price_of_book, double mean)
{
    double sum= 0.0;
    int number_of_books = price_of_book.size();

    for (double price : price_of_book)
        sum += pow((price - mean), 2);

    return sqrt((1.0 / (number_of_books - 1)) * sum);
}

double standard_error(double standard_deviation, int number_of_books)
{
    return standard_deviation / sqrt(number_of_books);
}

int main()
{
    std::string filename = "books_data.dat";
    std::vector<Book> books = read_file(filename);
    if (books.empty())
    {
        std::cerr << "No data found in file.\n";
        return 1;
    }

    // ... same user interaction logic ...
    std::cout << "\nHere is the full unfiltered books list:\n " << std::endl;
    print_books(books);

    std::cout << "\nWould you like to print all books (A) or filter by subject (S)? ";
    char choice;
    std::cin >> choice;

    std::vector<Book> selected_books = books;

    if (choice == 'S' || choice == 's')
    {
        std::string subject;
        std::cout << "Enter subject: ";
        std::cin.ignore();
        std::getline(std::cin, subject);
        selected_books = filter_books_by_subject(books, subject);
    }

    std::cout << "\nDo you want to sort books by author? (Y/N): ";
    char sort_choice;
    std::cin >> sort_choice;

    if (sort_choice == 'Y' || sort_choice == 'y')
    {
        sort_books(selected_books);
    }

    std::cout << selected_books.size() << "books in:" ;
    print_books(selected_books);

    // stats example
    std::vector<double> prices;
    for (auto &b : selected_books) prices.push_back(b.price);
    double mean = mean_price(prices);
    double stddv = standard_deviation(prices, mean);
    double stderr = standard_error(stddv, prices.size());

    std::cout << "\nStatistics for current selection:\n"
              << "Mean Price: £" << std::fixed << std::setprecision(2) << mean << "\n"
              << "Standard Deviation: £" << stddv << "\n"
              << "Stdandard Error: £" << stderr << "\n";

    return 0;
}
