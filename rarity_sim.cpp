#include <iostream>
#include <random>
#include <string>
#include <vector>

struct CardGroup {
    std::string rarity_name;
    std::vector<std::string> ids;
    double weight; // базовый вес
};

struct RarityAdjust {
    std::string name;
    double coeff; // коэффициент усиления от Luck
};

int main() {
    // --- Подсказка по коэффициентам (справочная табличка, неисполняемая) ---
    // Формула: factor = 1 + (Luck - 1) * coeff.
    // Пример: Luck=2, coeff=0.8  -> factor = 1 + 1*0.8 = 1.8 (вес +80%).
    // Пример: Luck=3, coeff=0.4  -> factor = 1 + 2*0.4 = 1.8 (вес +80%).
    // Common -> coeff=0.0 -> +0% за каждую единицу Luck сверх 1 (Luck=2 -> x1.0)
    // Uncommon -> coeff=0.2 -> +20% за каждую единицу Luck сверх 1 (Luck=2 -> x1.2)
    // Rare -> coeff=0.4 -> +40% за каждую единицу Luck сверх 1 (Luck=2 -> x1.4)
    // Epic -> coeff=0.6 -> +60% за каждую единицу Luck сверх 1 (Luck=2 -> x1.6)
    // Legendary -> coeff=0.8 -> +80% за каждую единицу Luck сверх 1 (Luck=2 -> x1.8)
    // Mythical -> coeff=1.0 -> +100% за каждую единицу Luck сверх 1 (Luck=2 -> x2.0)
    // SecretCoccorico -> coeff=1.0 -> +100% за каждую единицу Luck сверх 1 (Luck=2 -> x2.0)
    // SecretOrso -> coeff=1.0 -> +100% за каждую единицу Luck сверх 1 (Luck=2 -> x2.0)
    // SecretScheletro -> coeff=1.0 -> +100% за каждую единицу Luck сверх 1 (Luck=2 -> x2.0)
    // -----------------------------------------------------------------------

    // --- Параметры удачи (меняются в одном месте) ----------------------------------
    // Luck = 1.0 означает отсутствие бонуса.
    // Формула множителя: factor = 1 + (Luck - 1) * coeff.
    // coeff трактуем как «+X долей (X*100%) к весу за каждую единицу Luck сверх 1».
    const double Luck = 1.0; // меняйте Luck здесь
    const std::vector<RarityAdjust> luck_coeffs = {
        {"Common", 0.0},
        {"Uncommon", 0.2},
        {"Rare", 0.4},
        {"Epic", 0.6},
        {"Legendary", 0.8},
        {"Mythical", 1.0},
        {"SecretCoccorico", 1.0},
        {"SecretOrso", 1.0},
        {"SecretScheletro", 1.0},
    };
    // ------------------------------------------------------------------------------
    std::vector<CardGroup> groups = {
        {"Common", {"WormaWira", "Micebookini", "FarfallaTerra"}, 30.0},
        {"Uncommon", {"GattiniAutobusini", "DogElCario", "MoosiniCamelio"}, 25.0},
        {"Rare", {"PesceSkateboardini", "LumacaQuattroocchi", "PippopotamoPera"}, 20.0},
        {"Epic", {"PatataMarina", "ElePuzzolino", "RhinarinoJetto"}, 15.0},
        {"Legendary", {"TringTringShellino", "CoccodrilloToilette", "ZebronioCipollino"}, 4.0},
        {"Mythical", {"RaffaStrapazza", "CucumbinoBello", "FrogPatefon"}, 3.0},
        {"SecretCoccorico", {"CoccoricoAllerta", "OrsoMeloncino", "Lavandinofono"}, 1.5},
        {"SecretOrso", {"OrsoFrigorifero", "PastaForchetta", "MuccaMicroonde"}, 1.0},
        {"SecretScheletro", {"ScheletroPesce", "AlberoRiccio"}, 0.5},
    };

    auto coeff_for = [&](const std::string& rarity_name) {
        for (const auto& c : luck_coeffs) {
            if (c.name == rarity_name) return c.coeff;
        }
        return 0.0;
    };

    double total_base_weight = 0.0;
    for (const auto& g : groups) {
        total_base_weight += g.weight;
    }

    std::vector<double> effective_weight;
    effective_weight.reserve(groups.size());
    double total_effective_weight = 0.0;
    for (const auto& g : groups) {
        double factor = 1.0 + (Luck - 1.0) * coeff_for(g.rarity_name);
        double w = g.weight * factor;
        effective_weight.push_back(w);
        total_effective_weight += w;
    }

    std::cout << "Параметр Luck (пока фиксирован): " << Luck << "\n";
    std::cout << "Группы редкостей (предварительная конфигурация):\n";
    for (std::size_t i = 0; i < groups.size(); ++i) {
        const auto& g = groups[i];
        double factor = effective_weight[i] / g.weight;
        std::cout << "  " << g.rarity_name << " | Базовый вес " << g.weight
                  << " | После Luck " << effective_weight[i]
                  << " (множитель " << factor << ") | ";
        for (std::size_t i = 0; i < g.ids.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << g.ids[i];
        }
        std::cout << "\n";
    }
    std::cout << "Суммарный базовый вес: " << total_base_weight << "\n";
    std::cout << "Суммарный вес после применения Luck: " << total_effective_weight << "\n";
    std::cout << "\n";

    // Симуляция выпадений
    const int trials = 100'000;
    std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<double> dist(0.0, total_effective_weight);

    std::vector<int> hits(groups.size(), 0);
    for (int t = 0; t < trials; ++t) {
        double r = dist(rng);
        double acc = 0.0;
        for (std::size_t i = 0; i < groups.size(); ++i) {
            acc += effective_weight[i];
            if (r <= acc) {
                ++hits[i];
                break;
            }
        }
    }

    std::cout << "Результаты симуляции (" << trials << " выпадений):\n";
    for (std::size_t i = 0; i < groups.size(); ++i) {
        double percent = 100.0 * static_cast<double>(hits[i]) / static_cast<double>(trials);
        std::cout << "  " << groups[i].rarity_name << ": " << percent << "%\n";
    }

    return 0;
}
