#include <iostream>
#include <vector>
#include <string>

struct Objet {
    std::string nom;
    std::string equipe;   
    bool contaminant;    

    Objet(std::string n, std::string e, bool c = false)
        : nom(n), equipe(e), contaminant(c) {}
};


void contaminer(Objet& a, Objet& b) {
    b.equipe = a.equipe;
    b.contaminant = true;

    std::cout << a.nom << " a contaminé " << b.nom
              << " → équipe : " << b.equipe << "\n";
}

int main() {
  
    std::vector<Objet> objets = {
        {"Objet1", "Rouge", true},   
                {"Objet2", "Bleu"},
        {"Objet3", "Vert"},
        {"Objet4", "Jaune"},
        {"Objet5", "Violet"}
    };

    std::cout << "État initial :\n";
    for (auto& o : objets) {
        std::cout << o.nom << " → " << o.equipe
                  << (o.contaminant ? " (contaminant)" : "") << "\n";
    }

    std::cout << "\nPropagation :\n";

   
    contaminer(objets[0], objets[2]);

  
    contaminer(objets[2], objets[4]);

  
    contaminer(objets[0], objets[3]);

    std::cout << "\nÉtat final :\n";
    for (auto& o : objets) {
        std::cout << o.nom << " → " << o.equipe
                  << (o.contaminant ? " (contaminant)" : "") << "\n";
    }

    return 0;
}