#ifndef CLOCK_HPP_INCLUDED
#define CLOCK_HPP_INCLUDED
#include <chrono>
#include <string>
#include <sstream>
#include <iomanip>

class Clock
{
    private :
        std::chrono::high_resolution_clock::time_point start;
        std::chrono::high_resolution_clock::time_point end;
    public :
        // Start the timer
        void startTimer()
        {
            start = std::chrono::high_resolution_clock::now();
        }

        // Stop the timer
        void stopTimer()
        {
            end = std::chrono::high_resolution_clock::now();
        }

        const double milliseconds() const
        {
            return std::chrono::duration<double, std::milli>(end - start).count();
        }

        const double microseconds() const
        {
            return std::chrono::duration<double, std::micro>(end - start).count();
        }

        const double seconds() const
        {
            return std::chrono::duration<double>(end - start).count();
        }

         std::string display(const char *label, int unit = 2) const
        {
            std::ostringstream out;

            out << std::fixed << std::setprecision(3);

            switch (unit) 
            {
                case 1: 
                {
                    out << label << seconds() << " s";
                    break;
                }

                case 3: 
                {
                    out << label << microseconds() << " microseconds";
                    break;
                }

                default: 
                {
                    out << label << milliseconds() << " ms";
                    break;
                }
            }

            return ("\n" + out.str());
        }
};


#endif