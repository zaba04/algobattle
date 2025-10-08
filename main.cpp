#include "generator.h"
#include <iostream>
#include <stdexcept>
#include <fstream>
#include "json.hpp" 

using json = nlohmann::json;
using ull = unsigned long long;

// =================================================================
// === IMPLEMENTACJA FUNKCJI I/O ZGODNA Z WZORCEM ===
// =================================================================

/**
 * @brief Odczytuje maksymalny rozmiar z pliku /input/max_size.txt.
 */
int read_max_size() {
    std::ifstream fin("/input/max_size.txt");

    if(!fin) {
        // Zgodnie z oryginalnym wzorcem, rzucamy wyjątek.
        throw std::runtime_error("reading max size error: /input/max_size.txt not found or accessible.");
    }

    int max_size = -1;
    if (!(fin >> max_size)) {
         throw std::runtime_error("reading max size error: Could not read integer from file.");
    }

    fin.close();
    return max_size;
}

/**
 * @brief Zapisuje instancję Brazilian Salesman do pliku /output/instance.json.
 * * UWAGA: Argumenty muszą pasować do sygnatury zadeklarowanej w Twoim wzorcu io.hpp.
 */
void write_instance(ull num_vertices, const std::vector<std::vector<int>>& edges, ull start, const std::vector<ull>& edge_weights) {
    json output_instance;
    
    // Mapowanie pól do JSON zgodnie ze schematem Brazilian Salesman
    output_instance["num_vertices"] = num_vertices;
    output_instance["edges"] = edges;
    output_instance["start"] = start;
    output_instance["edge_weights"] = edge_weights;

    std::ofstream fout("/output/instance.json");

    if(!fout) {
        throw std::runtime_error("writing instance error: Cannot open /output/instance.json for writing.");
    }

    fout << output_instance.dump();
    fout.close();
}

// Funkcja read_instance_json i write_solution nie są potrzebne w Generatorze.
// Jeśli by były, również musiałbyś je tutaj zdefiniować.

// =================================================================
// === GŁÓWNA LOGIKA GENERATORA ===
// =================================================================

int main() {
    BrazilianSalesmanGenerator generator;

    // --- Parametry dla generatora ---
    // Odczyt max_size
    int max_N_from_file = -1;
    try {
        max_N_from_file = read_max_size();
    } catch (const std::exception& e) {
        std::cerr << "Ostrzezenie: Nie mozna odczytac max_size. Uzywam domyslnych wartosci. " << e.what() << std::endl;
        // Kontynuuj, uzywajac wewnetrznych limitow
    }

    ull min_W = 1;
    ull max_W = 18446744073709551615ULL;

    // ---------------------------------
    
    try {
        // 1. Wygeneruj instancję
        BrazilianSalesmanInstance instance = generator.generate(min_W, max_W);

        // 2. Zapisz instancję do /output/instance.json używając zdefiniowanej powyżej funkcji
        write_instance(
            instance.num_vertices,
            instance.edges,
            instance.start_vertex,
            instance.edge_weights
        );

        
    } catch (const std::exception& e) {
        std::cerr << "Error while generating: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}

//#include "generator.h"
//#include <iostream>
//
//using ull = unsigned long long;
//
//int main() {
//    BrazilianSalesmanGenerator generator;
//
//    // --- Parametry dla generatora ---
//    // Używamy ull, aby obsłużyć maksymalny zakres.
//    ull min_W = 1;
//    // 2^64 - 1
//    ull max_W = 18446744073709551615ULL;
//    // Dodanie sufiksu ULL, by kompilator wiedział, że to ma być unsigned long long literal
//
//    // Usunięcie zakomentowanego, ale nieprawidłowego wcześniej kodu
//    
//    try {
//        BrazilianSalesmanInstance instance = generator.generate(min_W, max_W);
//
//        std::cout << instance.to_json() << std::endl;
//        
//    } catch (const std::exception& e) {
//        std::cerr << "Error while generating: " << e.what() << std::endl;
//        return 1;
//    }
//
//    return 0;
//}
