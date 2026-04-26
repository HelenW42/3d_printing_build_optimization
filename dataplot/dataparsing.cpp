#include <iostream>
#include <fstream>
#include <cmath>

int main(int argc, char* argv[])
{
    std::ifstream data("orientation_support_volume.csv");
    std::ofstream newData("parsed.csv");
    double r, theta, phi;
    while (data>>r>>theta>>phi)
    {
        newData << r*sin(theta)*cos(phi) << ", " << r*sin(theta)*sin(phi) << ", " << r*cos(theta) << std::endl;
    }

}
