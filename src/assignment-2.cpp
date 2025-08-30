// Written by: Aleksandar Taragoshev
// Student ID: 10630459
// PHYS30762 Programming in C++
// Assignment 2

// Program to compute mean, standard deviation and standard
// error of the a set of book prices. Data is read from file
// and parsed into respective categories. Checks are done
// throughout. The user is asked if they want to sort the
// pick a specific subject and if they want to sort by author.
// Finally, once the user has specified their filtering,
// statistics based on it are outputted.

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
    std::string delimiter = "    "; // Define delimiter to 4 spaces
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
        // Remove trailing '\r'
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        // Split line into exactly 4 parts based on "    " delimiter
        std::vector<std::string> parts = parse_data(line);
        if (parts.size() != 4) {
            // Check if the file is parsed correctly
            std::cerr << "Line "<< line << "is not separated by 4 spaces\n" << std::endl;
            continue;
        }

        Book book;
        // Convert the first part to double for price
        try
        {
            book.price = std::stod(parts[0]);
        } catch (const std::exception& e)
        // Check for invalid price inputs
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

// Convert a string to lowercase.
std::string to_lower(const std::string &s) {
  std::string result = s;
  std::transform(result.begin(), result.end(), result.begin(), 
                 [](unsigned char c) { return std::tolower(c); });
  return result;
}

// Sort books by author.
void sort_books(std::vector<Book>& books)
{
  std::sort(books.begin(), books.end(), [](const Book& a, const Book& b)
  {
      return a.author < b.author;
  });
}

// Filter by subject.
std::vector<Book> filter_books_by_subject(const std::vector<Book>& books, 
                                        const std::string& subject)
{
  std::vector<Book> filtered;
  for (auto &b : books)
  {
      if (to_lower(b.subject) == subject)
      {
          filtered.push_back(b);
      }
  }
  return filtered;
}

// Function to print all books.
void print_books(const std::vector<Book>& books)
{
    for (auto &b : books)
    {
        std::cout << b.to_string() << std::endl;
    }
}

// Function to print without subject. Used if user specifies subject themselves.
void print_books_no_subject(const std::vector<Book>& books)
{
    for (auto &b : books)
    {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2);
        // Omit subject
        oss << " | Price: £" << b.price
            << " | Author: " << b.author
            << " | Title: " << b.title;
        std::cout << oss.str() << std::endl;
    }
}


// Statistics.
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
    // Define Variables
    char choice;
    char sort_choice;
    bool filtered = false;
    bool sorted   = false;
    std::string filtered_subject;
    std::string user_input;

    // File Reading and checks
    std::string filename = "books_data.dat";
    std::vector<Book> books = read_file(filename);
    if (books.empty())
    {
        std::cerr << "No data found in file.\n";
        return 1;
    }

    std::vector<Book> selected_books = books;

    // Print out the full formatted book list.
    std::cout << "\nHere is the full unfiltered books list:\n \n";
    print_books(books);

    // Ask user about book subjects.
    std::cout << "\nThere are 3 book categories: Physics, Chemistry and Mathematics.\n \nWould you like information about all books (A) or filter by subject (S)? ";
    std::cin >> choice;

    // Filter by subject if user requests.
    if (choice == 'S' || choice == 's')
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        while (true)
        {
            std::cout << "\nEnter subject: ";
            std::getline(std::cin, user_input);
          	filtered_subject = to_lower(user_input);
            // Ask user to try again if the entered subject was incorrect.
            if (filtered_subject.empty())
            {
                std::cout << "Empty subject. Please try again.\n";
                continue;
            }

            selected_books = filter_books_by_subject(books, filtered_subject);
            if (!selected_books.empty())
            {
                filtered = true;
                break; // success
            }
            else
            {
                std::cout << "No books found for subject '" 
                          << filtered_subject 
                          << "'. Please try again.\n";
            }
        }
    }

    // Ask user if they want to sort by author.
    while(true)
    {
      std::cout << "\nDo you want to sort books by author? (Y/N): ";
      std::cin >> sort_choice;

      // 5) Sort if user requests
      if (sort_choice == 'Y' || sort_choice == 'y')
      {
          sort_books(selected_books);
          sorted = true;
          break;
      }
      
      else if (sort_choice == 'N' || sort_choice == 'n')
      {
        // Do not sort.
        break;
      }

      else
      {
        std::cout << "\nInvalid input, please try again.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      }
    }

    if (filtered || sorted)
    {
        // If user filtered, omit subject in the final print.
        if (filtered)
        {
            std::cout << "\n" << selected_books.size() << " books in " 
                      << filtered_subject << ":\n";
            print_books_no_subject(selected_books);
        }
        else
        {
            // Print full books list sorted by author.
            std::cout << "\n" << selected_books.size() << " books (sorted by author):\n";
            print_books(selected_books);
        }
    }
    else
    {
      // If user neither filtered nor sorted do not reprint full unsorted list.
    }

    // Build vector of prices for the final selection
    std::vector<double> prices;
    for (auto &b : selected_books) {
        prices.push_back(b.price);
    }

    double mean = mean_price(prices);
    double stddv = standard_deviation(prices, mean);
    double stderr = standard_error(stddv, prices.size());

    std::cout << "\nStatistics for current selection:\n"
              << "\nMean Price: £" << std::fixed << std::setprecision(2) << mean << "\n"
              << "\nStandard Deviation: £" << stddv << "\n"
              << "\nStandard Error: £" << stderr << "\n";

    return 0;
}