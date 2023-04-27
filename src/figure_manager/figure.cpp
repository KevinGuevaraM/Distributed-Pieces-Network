#include "figure.hpp"

Figure::Figure(std::string& figure_str) {
    this->figure_str = figure_str;
    rapidjson::Document figure_json;
    figure_json.Parse(this->figure_str.c_str());
    if (!figure_json.HasParseError()) {
        this->figure.name = get_json_string(figure_json[NAME_STR]);
        this->figure.pieces = get_json_array(figure_json[PIECES_STR]);
        this->figure.size = get_json_uint(figure_json[SIZE_STR]);
    } else {
        this->figure.size = 0;
        std::cerr << "Failed to parse JSON." << std::endl;
    }
}

Figure::~Figure() {
    for (size_t i = 0; i < this->figure.size; i++) {
        delete this->figure.pieces[i];
    }
    delete[] this->figure.pieces;
}

void Figure::print_figure() {
    std::cout<< "Name: "  << this->figure.name   << std::endl;
    std::cout << "Pieces: " << std::endl;
    for (size_t i = 0; i < figure.size; i++) {
        std::cout << "  piece: " << this->figure.pieces[i]->piece << std::endl;
        std::cout << "  amount: " << this->figure.pieces[i]->amount << std::endl;
    }
    std::cout << "Total of pieces: "  <<  this->figure.size  << std::endl;
}

std::string Figure::get_json_string(const rapidjson::Value& object) {
    if (!object.IsString()) {
        std::cerr << "ERROR: Object is not a string" << std::endl;
        return "";
    }
    return object.GetString();
}

uint Figure::get_json_uint(const rapidjson::Value& object) {
    if (!object.IsUint()) {
        std::cerr << "ERROR: Object is not a uint" << std::endl;
        return 0;
    }
    return object.GetUint();
}

pieces_t** Figure::get_json_array(const rapidjson::Value& object) {
    if (!object.IsArray()) {
        std::cerr << "ERROR: Object is not an array" << std::endl;
        return NULL;
    }
    pieces_t** pieces = new pieces_t*[object.Size()];
    for (rapidjson::SizeType i = 0; i < object.Size(); i++) {
        const rapidjson::Value& piece_object = object[i];
        if (piece_object.HasMember(PIECE_STR) && piece_object.HasMember(AMOUNT_STR)) {
            pieces[i] = new pieces_t();
            pieces[i]->piece = get_json_string(piece_object[PIECE_STR]);
            pieces[i]->amount = get_json_uint(piece_object[AMOUNT_STR]);
        }
    }
    return pieces;
}

char* Figure::get_figure_name() {
    char* name = new char[this->figure.name.length()+1];
    snprintf(name, this->figure.name.length()+1, "%s", this->figure.name.c_str());
    std::cout << " get_figure_name: " << name << std::endl;
    return name;
}

size_t Figure::get_figure_size() {
    return this->figure.size;
}

std::vector<std::string> Figure::getFiguresList(std::string figure_buffer) {
    std::vector<std::string> figureList;
    std::stringstream ss(figure_buffer); 
    std::string figure;
    
    while (std::getline(ss, figure, ',')) {
        figureList.push_back(figure);
    }
    return figureList;
}
