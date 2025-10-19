#include "TreeGraph.hpp"
#include <fstream>
#include <iostream>

int main(){
    std::string input_path, output_path;
    std::cout << "Enter input_path:\n";
    std::cin >> input_path;
    std::cout << "Enter output_path:\n";
    std::cin >> output_path;

    std::ifstream input_file(input_path);
    std::ofstream output_file(output_path);
    unsigned err_code = 0;
    TreeGraph graph(input_file, output_file, err_code);
    if(err_code != 0) return 1;
    graph.check_features();
    graph.print_result();
}