#include <iostream>
#include <vector>

#define N 3

using namespace std;

enum Color { White, Orange, Green, Red, Blue, Yellow };

typedef vector<Color> Row;
typedef vector<Row> Face;
typedef vector<Face> Cube;

struct Position {
    int x, y, z;

    Position(int x, int y, int z) : x(x), y(y), z(z) {}

    friend ostream& operator<<(ostream& out, const Position& position) noexcept {
        out << position.x << " " << position.y << " " << position.z;
        return out;
    }
};

ostream& operator<<(ostream& out, const Color& color) noexcept {
    switch (color) {
        case 0:
            out << "White";
            break;
        case 1:
            out << "Orange";
            break;
        case 2:
            out << "Green";
            break;
        case 3:
            out << "Red";
            break;
        case 4:
            out << "Blue";
            break;
        case 5:
            out << "Yellow";
            break;
    }
    return out;
}

const Cube cube = {
    {
        {White, Yellow, Red},
        {White, White, Red},
        {Green, Orange, Blue}
    },
    {
        {Orange, Orange, Red},
        {Yellow, Red, White},
        {Yellow, Blue, Blue}
    },
    {
        {White, Yellow, White},
        {Red, Blue, Blue},
        {Orange, Yellow, Orange}
    },
    {
        {Red, Green, Green},
        {Red, Orange, Blue},
        {Green, Green, Green}
    },
    {
        {Yellow, Red, Blue},
        {Orange, Green, Blue},
        {Orange, Orange, Blue}
    },
    {
        {Yellow, Green, Yellow},
        {White, Yellow, White},
        {Red, Green, White}
    }
};

vector<Position> look_for(const Cube& cube, Color color, string pos) {
    vector<Position> positions;
    if (pos == "mid")
        for (int i = 0; i < cube.size(); i++) {
            if (cube[i][0][1] == color) positions.emplace_back(i, 0, 1);
            if (cube[i][1][0] == color) positions.emplace_back(i, 1, 0);
            if (cube[i][1][2] == color) positions.emplace_back(i, 1, 2);
            if (cube[i][2][1] == color) positions.emplace_back(i, 2, 1);
        }
    return positions;
}

Face transpose(const Face& face) {
    Face res(3, Row(3));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            res[i][j] = face[N - j - 1][i];
    return res;
}

Face counter_transpose(const Face& face) {
    Face res(3, Row(3));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            res[i][j] = face[j][N - i - 1];
    return res;
}

Cube u_clockwise(const Cube& cube) {
    Cube copy(cube);
    copy[0] = transpose(cube[0]);
    for (int i = 3; i >= 1; i--)
        copy[i][0] = cube[i + 1][0];
    copy[4][0] = cube[1][0];
    return copy;
}

Cube l_clockwise(const Cube& cube) {
    Cube copy(cube);
    copy[1] = transpose(cube[1]);

    for (int i = 0; i < N; i++) {
        copy[2][i][0] = cube[0][i][0];
        copy[5][i][0] = cube[2][i][0];
        copy[4][i][2] = cube[5][N - i - 1][0];
        copy[0][i][0] = cube[4][N - i - 1][2];
    }

    return copy;
}

Cube f_clockwise(const Cube& cube) {
    Cube copy(cube);
    copy[2] = transpose(cube[2]);

    for (int i = 0; i < N; i++) {
        copy[3][i][0] = cube[0][2][i];
        copy[1][i][2] = cube[5][0][i];
        copy[5][0][i] = cube[3][N - i - 1][0];
        copy[0][2][i] = cube[1][N - i - 1][2];
    }

    return copy;
}

Cube r_clockwise(const Cube& cube) {
    Cube copy(cube);
    copy[3] = transpose(cube[3]);

    for (int i = 0; i < N; i++) {
        copy[0][i][2] = cube[2][i][2];
        copy[2][i][2] = cube[5][i][2];
        copy[5][i][2] = cube[4][N - i - 1][0];
        copy[4][i][0] = cube[0][N - i - 1][2];
    }

    return copy;
}

Cube b_clockwise(const Cube& cube) {
    Cube copy(cube);
    copy[4] = transpose(cube[4]);

    for (int i = 0; i < N; i++) {
        copy[0][0][i] = cube[3][i][2];
        copy[5][2][i] = cube[1][i][0];
        copy[1][i][0] = cube[0][0][N - i - 1];
        copy[3][i][2] = cube[5][2][N - i - 1];
    }

    return copy;
}

Cube d_clockwise(const Cube& cube) {
    Cube copy(cube);
    copy[5] = transpose(cube[5]);
    for (int i = 2; i <= 4; i++)
        copy[i][2] = cube[i - 1][2];
    copy[1][2] = cube[4][2];
    return copy;
}

void print(const vector<Position>& positions) {
    for (const auto& i : positions)
        cout << i << endl;
}

void print(const Face& face) {
    for (const auto& i : face)
        for (const auto& j : i)
            cout << j << " ";
    cout << endl;
}

void print(const Cube& cube) {
    for (const auto& face : cube)
        print(face);
    cout << endl;
}

int main() {
    Cube shuffled = d_clockwise(d_clockwise(l_clockwise(f_clockwise(b_clockwise(r_clockwise(cube))))));
    print(shuffled);
    return 0;
}
