#include <chrono>
#include <string>
#include <sstream>
#include <iomanip>



class Clock 
{
    private:
        std::chrono::time_point<std::chrono::high_resolution_clock> start_time;
    public:
        Clock() 
        {
            start_time = std::chrono::high_resolution_clock::now();
        }

        std::string elapsed() 
        {
            auto end_time = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count();

            std::ostringstream oss;
            oss << std::fixed << std::setprecision(3) << (duration / 1000.0) << " seconds";
            return oss.str();
        }
};