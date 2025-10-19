#include "TreeGraph.hpp"
#include <algorithm>
#include <utility>
#include <vector>
#include <iostream>
#include <unordered_set>

TreeGraph::TreeGraph(std::ifstream& input_file, std::ofstream& output_file,
    unsigned& err_code) : input_file(input_file), output_file(output_file)
{
    unsigned n = 0;
    input_file >> n;
    if(n == 0){
        err_code = 2;
        return;
    }
    graph_mat = std::vector<std::vector<unsigned>>(n, std::vector<unsigned>(n, 0));
    
    // Просто считываем граф, пока без проверок
    for(unsigned i = 0; i < n; ++i){
        for(unsigned j = 0; j < n; ++j){
            int m;
            input_file >> m;
            if (m != 0){
                graph_mat[i][j] = 1;
            }
        }
    }
    vertex_count = n;
}

void TreeGraph::check_features(){
    if(graph_mat.empty()){
        return;
    }
    
    bool cycle_found = false;
    // Пара вершин на которых обнаружен цикл
    std::pair<unsigned, unsigned> cycle_pair;

    std::vector<unsigned> visited(vertex_count, 0);
    std::vector<int> parents(vertex_count, -1);

    // Принадлежность вершины к компоненте
    std::vector<unsigned> comp_num(vertex_count, -1);
    // Номер текущей компоненты
    unsigned cur_comp = 0;

    // Пройдёмся по диагонали - уберём кольца, учтя их
    for(unsigned i = 0; i < vertex_count; ++i){
        if(graph_mat[i][i] != 0){
            cycle_found = true;
            cycle_pair = {i, i};
            ++edge_count;
            graph_mat[i][i] = 0;
        }
    }

    // Чтобы пройти все вершины делаем общий цикл
    for(unsigned v = 0; v < vertex_count; ++v){
        if(visited[v] != 0) continue;

        components.push_back({});

        std::vector<unsigned> stack;
        stack.push_back(v);
        while(!stack.empty()){
            auto cur = stack.back();
            bool is_advanced = false;
            for(unsigned u = 0; u < vertex_count; ++u){
                if(graph_mat[cur][u] == 0) continue;

                if(visited[u] == 0){
                    stack.push_back(u);
                    is_advanced = true;
                    parents[u] = cur;
                    ++edge_count;
                }
                else{
                    // Если нашли посещённую вершину у которой предок не текущая вершина, значит нашли цикл
                    if((parents[cur] != u && parents[u] != cur)){
                        // Будем рассматриввать только первый цикл (по заданию)
                        if(!cycle_found){
                            cycle_found = true;
                            cycle_pair = {cur, u};
                        }
                    }
                }

            }
            visited[cur] = 1;
            comp_num[cur] = cur_comp;

            if(!is_advanced){
                stack.pop_back();
                components[cur_comp].push_back(cur);
            }
        }
        ++cur_comp;
    }

    if(cycle_found){
        auto a = cycle_pair.first;
        auto b = cycle_pair.second;

        if(a == b){
            cycle.push_back(a);
            cycle.push_back(b);
        }
        else{
            std::vector<unsigned> pathA, pathB;

            // Восстанавливаем пути для вершин в цикле
            int parent = parents[a];
            pathA.push_back(a);
            while(parent != -1){
                pathA.push_back(parent);
                parent = parents[parent];
            }

            parent = parents[b];
            pathB.push_back(b);
            while(parent != -1){
                pathB.push_back(parent);
                parent = parents[parent];
            }

            // Находим общую вершину
            std::unordered_set<int> setA(pathA.begin(), pathA.end());
            int common_vert = -1;
            for (auto& x : pathB) {
                if (setA.count(x)) {
                    common_vert = x; break;
                }
            }

            parent = a;
            while(parent != common_vert){
                cycle.push_back(parent);
                parent = parents[parent];
            }
            cycle.push_back(common_vert);
            std::vector<unsigned> cycle_pathB;
            parent = b;
            while(parent != common_vert){
                cycle_pathB.push_back(parent);
                parent = parents[parent];
            }
            std::reverse(cycle_pathB.begin(), cycle_pathB.end());
            for(auto& el: cycle_pathB){
                cycle.push_back(el);
            }
            cycle.push_back(a);
        }
    }

    // Запишем результаты анализа
    component_count = components.size();
    is_tree_numbered = edge_count == vertex_count - 1;
    is_tree = !cycle_found && component_count == 1;
}

void TreeGraph::print_result(){
    if(!output_file.is_open()) return;
    if(vertex_count == 0) return;
    if(is_tree){
        output_file << "Граф - дерево\n";
    }
    else{
        output_file << "Граф - НЕ дерево\n";
    }
    if(is_tree_numbered){
        output_file << "Граф - древочисленный\n";
    }
    else{
        output_file << "Граф - НЕ древочисленный\n";
        output_file << "Вершин - " << vertex_count << " Рёбер - " << edge_count << "\n";
    }
    if(!cycle.empty()){
        output_file << "Обнаружен цикл: ";
        for(auto& el: cycle){
            output_file << el + 1 << " ";
        }
        output_file << "\n";
    }
    if(component_count != 1){
        output_file << "Нарушена связность:\n";
        for(unsigned i = 0; i < component_count; ++i){
            output_file << "Компонента " << i+1 << ": ";
            for(auto& el: components[i]){
                output_file << el + 1 << " ";
            }
            output_file << "\n";
        }
    }
}