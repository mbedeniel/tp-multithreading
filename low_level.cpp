#include <chrono>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>

#include <cpr/cpr.h>
#include <Eigen/Dense>
#include <nlohmann/json.hpp>

using json = nlohmann::json;


// ============================================================
// Task class
// ============================================================

class Task {

public:

    int identifier;
    Eigen::Index size;

    Eigen::MatrixXd a;
    Eigen::VectorXd b;
    Eigen::VectorXd x;

    double time;


    // Constructor using size
    explicit Task(Eigen::Index n, int identifier = 0)
        : identifier(identifier),
        size(n),
        a(size, size),
        b(size),
        x(Eigen::VectorXd::Zero(size)),
        time(0.0)
    {
        // Generate random matrix between 0 and 1
        a = ((Eigen::MatrixXd::Random(size, size).array() + 1.0) / 2.0).matrix();

        // Make the matrix strictly diagonally dominant
        a.diagonal().array() += static_cast<double>(size);

        // Generate random vector between 0 and 1
        b = ((Eigen::VectorXd::Random(size).array() + 1.0) / 2.0).matrix();
    }


    // Constructor using JSON
    explicit Task(const json& data)
        : identifier(data.at("identifier").get<int>()),
          size(data.at("size").get<Eigen::Index>()),
          a(size, size),
          b(size),
          x(size),
          time(data.at("time").get<double>())
    {
        const json& matrix_a = data.at("a");
        const json& vector_b = data.at("b");
        const json& vector_x = data.at("x");

        // Reconstruct matrix A
        for (Eigen::Index i = 0; i < size; ++i) {

            const std::size_t row = static_cast<std::size_t>(i);

            for (Eigen::Index j = 0; j < size; ++j) {

                a(i, j) = matrix_a[row][static_cast<std::size_t>(j)].get<double>();
            }

            b(i) = vector_b[row].get<double>();
            x(i) = vector_x[row].get<double>();
        }
    }


    // Solve Ax = b
    void work() {

        auto start = std::chrono::steady_clock::now();

        x = a.partialPivLu().solve(b);

        auto end = std::chrono::steady_clock::now();

        time = std::chrono::duration<double>(end - start).count();

        if (!x.allFinite()) {
            throw std::runtime_error("Invalid numerical solution");
        }
    }


    // Serialize the Task into JSON
    json toJson() const {

        json matrix_a = json::array();
        json vector_b = json::array();
        json vector_x = json::array();

        // Convert Eigen matrix to JSON
        for (Eigen::Index i = 0; i < size; ++i) {

            json row = json::array();

            for (Eigen::Index j = 0; j < size; ++j) {

                row.push_back(a(i, j));
            }

            matrix_a.push_back(row);

            vector_b.push_back(b(i));
            vector_x.push_back(x(i));
        }

        return {
            {"identifier", identifier},
            {"size", size},
            {"a", matrix_a},
            {"b", vector_b},
            {"x", vector_x},
            {"time", time}
        };
    }
};


// ============================================================
// C++ Minion
// ============================================================

int main(int argc, char* argv[]) {

    try {

        const std::string proxy_url = "http://localhost:8000";

        // Number of tasks to process
        int number_of_tasks = 10;

        if (argc >= 2) {
            number_of_tasks = std::stoi(argv[1]);
        }

        if (number_of_tasks <= 0) {
            throw std::invalid_argument("Number of tasks must be positive");
        }

        // Optional: configure Eigen threads
        if (argc >= 3) {

            int threads = std::stoi(argv[2]);

            if (threads < 0) {
                throw std::invalid_argument("Thread count cannot be negative");
            }

            Eigen::setNbThreads(threads);
        }

        if (argc > 3) {
            throw std::invalid_argument(
                "Usage: low_level [number_of_tasks] [number_of_threads]"
            );
        }

        std::cout << "C++ Minion started." << std::endl;

        std::cout << "Eigen threads: "
                  << Eigen::nbThreads() << std::endl;

        auto total_start = std::chrono::steady_clock::now();


        // Process tasks
        for (int i = 0; i < number_of_tasks; ++i) {

            // --------------------------------------------
            // 1. GET: Retrieve a task from the Python proxy
            // --------------------------------------------

            cpr::Response response =
                cpr::Get(cpr::Url{proxy_url});

            if (response.status_code != 200) {

                throw std::runtime_error(
                    "GET request failed: HTTP " +
                    std::to_string(response.status_code)
                );
            }


            // --------------------------------------------
            // 2. Deserialize the JSON into a Task
            // --------------------------------------------

            json data = json::parse(response.text);

            Task task(data);

            std::cout << "Minion: Working on task "
                      << task.identifier << std::endl;


            // --------------------------------------------
            // 3. Execute the task using Eigen
            // --------------------------------------------

            task.work();

            std::cout << "Minion: Task "
                      << task.identifier
                      << " completed in "
                      << task.time
                      << " seconds." << std::endl;


            // --------------------------------------------
            // 4. Serialize the completed Task
            // --------------------------------------------

            std::string result = task.toJson().dump();


            // --------------------------------------------
            // 5. POST: Return the result to the Python proxy
            // --------------------------------------------

            cpr::Response post_response = cpr::Post(
                cpr::Url{proxy_url},
                cpr::Body{result},
                cpr::Header{{"Content-Type", "application/json"}}
            );

            if (post_response.status_code != 200) {

                throw std::runtime_error(
                    "POST request failed: HTTP " +
                    std::to_string(post_response.status_code)
                );
            }

            json confirmation = json::parse(post_response.text);

            if (confirmation.value("status", std::string{}) != "ok") {

                throw std::runtime_error(
                    "Proxy did not confirm the result"
                );
            }

            std::cout << "Minion: Result "
                      << task.identifier
                      << " returned successfully."
                      << std::endl;

        }


        auto total_end = std::chrono::steady_clock::now();

        double total_time =
            std::chrono::duration<double>(
                total_end - total_start
            ).count();


        std::cout << "\nC++ Minion finished." << std::endl;

        std::cout << "Tasks processed: "
                  << number_of_tasks << std::endl;

        std::cout << "Total execution time: "
                  << total_time << " seconds."
                  << std::endl;


    }
    catch (const std::exception& e) {

        std::cerr << "Error: " << e.what() << std::endl;

        return 1;
    }

    return 0;
}