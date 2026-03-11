#include <iostream>
#include "Grid.h"
#include "Solver.h"
#include "Loader/IGridLoader.h"
#include "Loader/GridLoaderFactory.h"

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage : " << argv[0] << " [json|text] fichier" << std::endl;

        return 1;
    }

    std::string format = argv[1];
    std::string filename = argv[2];

    auto loader = GridLoaderFactory::createLoader(format);
    if (!loader) {
        std::cerr << "Format non reconnu : " << format << std::endl;
        return 1;
    }

    Grid grid = loader->loadFromFile(filename);
    std::cout << "\n📋 Grille initiale :\n";
    grid.print();

    Solver solver;
    if (solver.solve(grid)) {
        std::cout << "\n✅ Solution trouvée :\n";
        grid.print();
    } else {
        std::cout << "\n❌ Aucune solution possible.\n";
    }

    return 0;
}
