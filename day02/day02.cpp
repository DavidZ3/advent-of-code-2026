#include <fstream>
#include <iostream>
#include <string>

#define N_LOCS 6

int calcDistanceToNext(int idOld, int idNew) {
    if (idNew > idOld) {
        return idNew - idOld;
    }
    return N_LOCS - idOld + idNew;
}

int colorToId(char c) {
    switch (c) {
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
    }
    return -1;
}

int main() {
    /* The repeating waypoint are always:
     roygbv roygbv roygbv roygbv roygbv roygbv roygbv roygbv...
     We can probably think of this a numbers with modulo 6 for now
    */
    std::ifstream f("input.txt");
    std::string s;
    std::getline(f, s);
    f.close();

    int totalDist {0};
    int idOld {0};
    int idNew {0};
    for (char c : s) {
        idNew = colorToId(c);
        if (idNew != -1) {
            totalDist += calcDistanceToNext(idOld, idNew);
        }
        idOld = idNew;
    }
    std::cout << "Part 1 - Total distance: " << totalDist << std::endl;


    /* For part 2 we can probably just greedy it - could use a map but it's just 5 values so maybe an array or struct */
    /* Could make this more efficient but ceebs unless it takes to long to run */
    std::array <int, N_LOCS> idOccs {0};

    int id {0};
    for (char c : s){
        id = colorToId(c);
        if ((id >= 0) && (id < N_LOCS)) {
            idOccs[id]++;
        }
    }
    int totalDist2 {0};

    /* It looks like all the symbols are present at least once so we can write dodgy code */
    totalDist2 = (idOccs[0] * 6)
                    + 5 + ((idOccs[5] - 1) * 6)
                    + 5 + ((idOccs[4] - 1) * 6)
                    + 5 + ((idOccs[3] - 1) * 6)
                    + 5 + ((idOccs[2] - 1) * 6)
                    + 5 + ((idOccs[1] - 1) * 6);

    std::cout << "Part 2 - Max distance: " << totalDist2 << std::endl;

    return 0;
}