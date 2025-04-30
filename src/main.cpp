// #include "../include/effect/EffectFactory.hpp"
// #include <iostream>

// int main() {
//     EffectFactory::registerEffectFromFile("effects.txt");

//     auto effect1 = EffectFactory::createEffect("fire_burst", 3);
//     auto effect2 = EffectFactory::createEffect("poison_dot", 4);

//     if (effect1) {
//         std::cout << "Created Effect: " << effect1->getName() << " Level: " << effect1->getLevel() << "\n";
//     } else {
//         std::cout << "Failed to create fire_burst\n";
//     }

//     if (effect2) {
//         std::cout << "Created Effect: " << effect2->getName() << " Level: " << effect2->getLevel() << "\n";
//     } else {
//         std::cout << "Failed to create poison_dot\n";
//     }

//     return 0;
// }