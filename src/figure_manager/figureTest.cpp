#include "figure.hpp" 
std::string read_json_file(std::string& file_name);

int FigureTest() {
    //for testing run the program with the argument figures/dog.json
    // std::string file_name(argv[1]);
    std::string file_name = "figures/dog.json";
    std::string figure_str = read_json_file(file_name);
    Figure* pieces = new Figure(figure_str);
    pieces->print_figure();
    delete pieces;
}

std::string read_json_file(std::string& file_name) {
    std::ifstream file(file_name);
    if (!file.is_open()) {
        std::cerr << "ERROR: Unable to open file: " << file_name << std::endl;
        return "";
    }
    std::string json_string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    file.close();
    return json_string;
}