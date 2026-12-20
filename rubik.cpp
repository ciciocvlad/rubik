#include <iostream>
#include <vector>
#include <functional>

#define N 3

using namespace std;

enum Color { White, Green, Red, Blue, Orange, Yellow };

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

    friend bool operator==(const Position&, const Position&) = default;
};

ostream& operator<<(ostream& out, const Color& color) noexcept {
    switch (color) {
        case 0:
            out << "White";
            break;
        case 1:
            out << "Green";
            break;
        case 2:
            out << "Red";
            break;
        case 3:
            out << "Blue";
            break;
        case 4:
            out << "Orange";
            break;
        case 5:
            out << "Yellow";
            break;
    }
    return out;
}

const Cube cube = {
    {
        {White, White, White},
        {White, White, White},
        {White, White, White}
    },
    {
	{Green, Green, Green},
	{Green, Green, Green},
	{Green, Green, Green}
    },
    {
        {Red, Red, Red},
        {Red, Red, Red},
        {Red, Red, Red}
    },
    {
	{Blue, Blue, Blue},
	{Blue, Blue, Blue},
	{Blue, Blue, Blue}
    },
    {
        {Orange, Orange, Orange},
        {Orange, Orange, Orange},
        {Orange, Orange, Orange}
    },
    {
        {Yellow, Yellow, Yellow},
        {Yellow, Yellow, Yellow},
        {Yellow, Yellow, Yellow}
    }
};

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

Cube u_counterclockwise(const Cube& cube) {
  Cube copy(cube);
  copy[0] = counter_transpose(cube[0]);
  for (int i = 2; i <= 4; i++) copy[i][0] = cube[i - 1][0];
  copy[1][0] = cube[4][0];
  return copy;
}

Cube l_counterclockwise(const Cube& cube) {
  Cube copy(cube);
  copy[1] = counter_transpose(cube[1]);
  
  for (int i = 0; i < N; i++) {
    copy[0][i][0] = cube[2][i][0];
    copy[2][i][0] = cube[5][i][0];
    copy[5][i][0] = cube[4][i][0];
    copy[4][i][2] = cube[0][i][0];
  }

  return copy;
}

Cube f_counterclockwise(const Cube& cube) {
  Cube copy(cube);
  copy[2] = counter_transpose(cube[2]);

  for (int i = 0; i < N; i++) {
    copy[0][2][i] = cube[3][i][0];
    copy[1][i][2] = cube[0][2][N - i - 1];
    copy[3][i][0] = cube[5][0][N - i - 1];
    copy[5][0][i] = cube[1][i][2];
  }

  return copy;
}

Cube r_counterclockwise(const Cube& cube) {
  Cube copy(cube);
  copy[3] = counter_transpose(cube[3]);

  for (int i = 0; i < N; i++) {
    copy[2][i][2] = cube[0][i][2];
    copy[5][i][2] = cube[2][i][2];
    copy[0][i][2] = cube[4][N - i - 1][0];
    copy[4][i][0] = cube[5][N - i - 1][0];
  }

  return copy;
}

Cube b_counterclockwise(const Cube& cube) {
  Cube copy(cube);
  copy[4] = counter_transpose(cube[4]);

  for (int i = 0; i < N; i++) {
    copy[0][0][i] = cube[1][N - i - 1][0];
    copy[1][i][0] = cube[5][2][i];
    copy[3][i][2] = cube[0][0][i];
    copy[5][2][i] = cube[3][N - i - 1][2];
  }

  return copy;
}

Cube d_counterclockwise(const Cube& cube) {
  Cube copy(cube);
  copy[5] = counter_transpose(cube[5]);
  for (int i = 1; i <= 3; i++) copy[i][2] = cube[i + 1][2];
  copy[4][2] = cube[1][2];
  return copy;
}

Position* find_white(const Cube& cube) {
  for (int i = 0; i < 6; i++)
    for (int j = 0; j < 3; j++)
      for (int k = 0; k < 3; k++)
	if (i != 5 && (j != 1 && k == 1 || j == 1 && k != 1) && cube[i][j][k] == White)
	  return new Position(i, j, k);

  return nullptr;
}

bool is_white_in_position(const Cube& cube, const Position& position) {
  return cube[position.x][position.y][position.z] == White;
}

vector<function<Cube(const Cube&)>> get_rotations_until_no_white(Cube cube, const Position& position) {
  vector<function<Cube(const Cube&)>> functions;

  while (is_white_in_position(cube, position)) {
    functions.push_back(d_clockwise);
    cube = d_clockwise(cube);
  }

  return functions;
}

vector<function<Cube(const Cube&)>> get_rotations(const Cube& cube, const Position* const position, const vector<function<Cube(const Cube&)>>& functions) {
  const vector<function<Cube(const Cube&)>> rotations = get_rotations_until_no_white(cube, position);
  rotations.insert(rotations.end(), functions.begin(), functions.end());
  return rotations;
}

vector<function<Cube(const Cube&)>> get_sequence(const Cube& cube, const Position* const position) {
  if (*position == Position(0, 0, 1))
    return get_rotations(cube, Position(5, 2, 1), vector<function<Cube(const Cube&)>>{b_clockwise, b_clockwise});
  if (*position == Position(0, 1, 0))
    return get_rotations(cube, Position(5, 1, 0), vector<function<Cube(const Cube&)>>{l_clockwise, l_clockwise});
  if (*position == Position(0, 2, 1))
    return get_rotations(cube, Position(5, 0, 1), vector<function<Cube(const Cube&)>>{f_clockwise, f_clockwise});
  if (*position == Position(0, 1, 2))
    return get_rotations(cube, Position(5, 1, 2), vector<function<Cube(const Cube&)>>{r_clockwise, r_clockwise});

  if (*position == Position(1, 0, 1))
    return get_rotations(cube, Position(5, 0, 1), vector<function<Cube(const Cube&)>>{l_clockwise, f_counterclockwise});
  if (*position == Position(1, 1, 0))
    return get_rotations(cube, Position(5, 2, 1), vector<function<Cube(const Cube&)>>{b_clockwise});
  if (*position == Position(1, 1, 2))
    return get_rotations(cube, Position(5, 0, 1), vector<function<Cube(const Cube&)>>{f_clockwise});
  if (*position == Position(1, 2, 1))
    return get_rotations(cube, Position(5, 2, 1), vector<function<Cube(const Cube&)>>{l_clockwise, b_clockwise});

  return vector<function<Cube(const Cube&)>>();
}

Cube get_daisy(Cube cube) {
  Position* white;

  do {
    white = find_white(cube);

    for (const auto& func : get_sequence(cube, white))
      cube = func(cube);
  } while (white != nullptr);

  return cube;
}

int main() {
    Cube shuffled = d_clockwise(d_clockwise(l_clockwise(f_clockwise(b_clockwise(r_clockwise(cube))))));
    print(get_daisy(shuffled));
    return 0;
}
