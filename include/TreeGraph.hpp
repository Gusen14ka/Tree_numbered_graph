#pragma once

#include <fstream>
#include <vector>

class TreeGraph{
public:
    // err_code: 0 - ok, 1 - bad_input, 2 - empty_input
    TreeGraph(std::ifstream& input_file, std::ofstream& output_file, unsigned& err_code);
    void check_features();
    void print_result();
private:
    std::ifstream& input_file;
    std::ofstream& output_file;
    std::vector<std::vector<unsigned>> graph_mat;

    // Характеристика графа
    unsigned vertex_count = 0;
    unsigned edge_count = 0;
    unsigned component_count = 0;
    std::vector<std::vector<unsigned>> components;
    std::vector<unsigned> cycle;
    bool is_tree;
    bool is_tree_numbered;


};