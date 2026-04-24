#include <iostream>
#include <cstdlib>
#include <ctime>

int main() {
    // 1. Default seed (seed = 1)
    std::cout << "=== Default seed (always same sequence) ===" << std::endl;
    for (int i = 0; i < 5; i++)
        std::cout << rand() << " ";
    std::cout << std::endl;

    // // 2. Seed with time
    // srand(time(0));
    // std::cout << "\n=== Seeded with time(0) ===" << std::endl;
    // for (int i = 0; i < 5; i++)
    //     std::cout << rand() << " ";
    // std::cout << std::endl;

    // // 3. Same seed = same sequence
    // std::cout << "\n=== Seed 42, run 1 ===" << std::endl;
    // srand(42);
    // for (int i = 0; i < 5; i++)
    //     std::cout << rand() << " ";
    // std::cout << std::endl;

    // std::cout << "=== Seed 42, run 2 (identical) ===" << std::endl;
    // srand(42);
    // for (int i = 0; i < 5; i++)
    //     std::cout << rand() << " ";
    // std::cout << std::endl;

    // // 4. Range: [min, max]
    // srand(time(0));
    // std::cout << "\n=== Range [1, 6] (dice rolls) ===" << std::endl;
    // for (int i = 0; i < 10; i++)
    //     std::cout << (1 + rand() % 6) << " ";
    // std::cout << std::endl;

    // // 5. Range: [min, max] general
    // int min = 50, max = 100;
    // std::cout << "\n=== Range [50, 100] ===" << std::endl;
    // for (int i = 0; i < 10; i++)
    //     std::cout << (min + rand() % (max - min + 1)) << " ";
    // std::cout << std::endl;

    // // 6. Floating point [0.0, 1.0]
    // std::cout << "\n=== Float [0.0, 1.0] ===" << std::endl;
    // for (int i = 0; i < 5; i++)
    //     std::cout << (double)rand() / RAND_MAX << " ";
    // std::cout << std::endl;

    // // 7. Coin flip
    // std::cout << "\n=== Coin flips ===" << std::endl;
    // for (int i = 0; i < 10; i++)
    //     std::cout << (rand() % 2 == 0 ? "H" : "T") << " ";
    // std::cout << std::endl;

    // // 8. Random char a-z
    // std::cout << "\n=== Random chars (a-z) ===" << std::endl;
    // for (int i = 0; i < 10; i++)
    //     std::cout << (char)('a' + rand() % 26) << " ";
    // std::cout << std::endl;

    // // 9. Fisher-Yates shuffle
    // int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    // int n = 10;

    // std::cout << "\n=== Before shuffle ===" << std::endl;
    // for (int i = 0; i < n; i++)
    //     std::cout << arr[i] << " ";
    // std::cout << std::endl;

    // for (int i = n - 1; i > 0; i--) {
    //     int j = rand() % (i + 1);
    //     int tmp = arr[i];
    //     arr[i] = arr[j];
    //     arr[j] = tmp;
    // }

    // std::cout << "=== After shuffle ===" << std::endl;
    // for (int i = 0; i < n; i++)
    //     std::cout << arr[i] << " ";
    // std::cout << std::endl;

    // // 10. RAND_MAX value
    // std::cout << "\n=== RAND_MAX on this system ===" << std::endl;
    // std::cout << RAND_MAX << std::endl;

    // // 11. Pitfall: reseeding in loop (BAD)
    // std::cout << "\n=== Pitfall: reseeding in loop (may repeat) ===" << std::endl;
    // for (int i = 0; i < 5; i++) {
    //     srand(time(0)); // bad: same seed if loop runs within same second
    //     std::cout << rand() % 100 << " ";
    // }
    // std::cout << std::endl;

    // // 12. Correct way: seed once (GOOD)
    // std::cout << "\n=== Correct: seed once, call many times ===" << std::endl;
    // srand(time(0));
    // for (int i = 0; i < 5; i++)
    //     std::cout << rand() % 100 << " ";
    // std::cout << std::endl;

    return 0;
}