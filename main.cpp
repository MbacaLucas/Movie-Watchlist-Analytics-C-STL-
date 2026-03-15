#include <iostream>
#include <algorithm>
#include <string>
#include <iomanip>
#include <numeric>
#include <thread>
#include <chrono>

// Displays a visual loading animation in the console
void showLoading()
{
    std::cout << "Verifying data ";
    for (int i = 0; i < 3; ++i)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(400));
        std::cout << "." << std::flush; // Ensure dots appear one by one
    }
    std::cout << " [OK]\n\n";
}

// Displays a red-colored error message with an alert sound
void showError()
{
    std::cout << "\a";         // System alert beep
    std::cout << "\033[1;31m"; // ANSI Red Color
    std::cout << "ERROR: Invalid ID ";

    for (int i = 0; i < 3; ++i)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        std::cout << "!" << std::flush;
    }

    std::cout << "\033[0m" << "\nTRY AGAIN...\n"; // Reset color
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
}

// Master data structure for movie categories
struct Genre
{
    int id;
    std::string name;
};

// Data structure for movie records
struct Movie
{
    int id;
    int genreId;
    std::string title;
    double rating;
    bool iswatched;
};

int main()
{
    // Initializing catalog and empty storage
    std::vector<Genre> genres{{1, "Action"}, {2, "Sci-Fi"}, {3, "Drama"}};
    std::vector<Movie> movies{};
    bool keepRunning{true};
    char resetLoop{};

    while (keepRunning)
    {
        Movie newMovie{};
        bool isValid{false};
        int optionGenre{};
        char seenResponse{};

        // Category selection loop with validation
        do
        {
            std::cout << "[-----------------SELECT CATEGORY----------------]\n";
            for (const auto &category : genres)
            {
                std::cout << std::left
                          << std::setw(5)
                          << ""
                          << "[" << category.id << "]."
                          << category.name;
            }

            std::cout << "\n\nChoice: ";
            std::cin >> optionGenre;

            // Check if the entered ID exists in the catalog
            for (const auto &category : genres)
            {
                if (category.id == optionGenre)
                {
                    showLoading();
                    isValid = true;
                    break;
                };
            }

            if (!isValid)
            {
                showError();
            }

        } while (!isValid);

        // Assigning IDs and relations
        newMovie.genreId = optionGenre;
        newMovie.id = static_cast<int>(movies.size() + 1);

        std::cout << "Add a Movie For This Genre: ";
        std::getline(std::cin >> std::ws, newMovie.title); // Clean buffer and get full title

        std::cout << "Give It a Rating from (1 to 10): ";
        std::cin >> newMovie.rating;

        // Map char input to boolean state
        std::cout << "Have you seen this movie before (y/n): ";
        std::cin >> seenResponse;
        newMovie.iswatched = (seenResponse == 'y' || seenResponse == 'Y');

        movies.push_back(newMovie);

        std::cout << "Add Another One?(y/n): ";
        std::cin >> resetLoop;

        if (resetLoop == 'n' || resetLoop == 'N')
        {
            keepRunning = false;
        }
    };

    // --- REPORT GENERATION ---
    std::cout << "\n\n"
              << std::left
              << std::setw(20) << "Title"
              << std::setw(15) << "Genre"
              << std::setw(10) << "Rating"
              << "Watched?" << "\n";
    std::cout << std::string(55, '-') << "\n";

    for (const auto &movie : movies)
    {
        // Relational search to fetch Genre Name from ID
        auto it{std::find_if(genres.begin(), genres.end(), [movie](const Genre &genre)
                             { return movie.genreId == genre.id; })};

        if (it != genres.end())
        {
            std::cout
                << std::left
                << std::setw(20) << movie.title
                << std::setw(15) << it->name
                << std::setw(10) << std::fixed << std::setprecision(1) << movie.rating
                << (movie.iswatched ? "✅YES" : "⏳PENDING")
                << "\n";
        }
    }

    // --- DATA ANALYTICS ---
    std::cout << "\n"
              << std::string(55, '=') << "\n";

    // Count elements matching the "not watched" criteria
    int pending{static_cast<int>(std::count_if(movies.begin(), movies.end(), [](const Movie &movie)
                                               { return !movie.iswatched; }))};

    // Aggregate total ratings to calculate average
    double totalRating{std::accumulate(movies.begin(), movies.end(), 0.0, [](double acc, const Movie &movie)
                                       { return acc + movie.rating; })};

    double average{movies.empty() ? 0.0 : totalRating / movies.size()};

    std::cout << "MOVIES PENDING TO WATCH: " << pending << "\n";
    std::cout << "AVERAGE RATING:          " << std::fixed << std::setprecision(2) << average << "/10\n";

    return 0;
}