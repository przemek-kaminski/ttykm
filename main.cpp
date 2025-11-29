#include <iostream>
#include <vector>
#include <cctype>
#include <utility>
#include <algorithm>
#include <limits>
#include <utility>

using namespace std;

enum class Color {
    White,
    Black
};

enum class PieceType {
    Piece,
    Empty
};

struct Piece {
    PieceType type = PieceType::Empty;
    Color color = Color::White;
};

enum class Board_type { 
    Past,
    Present,
    Future
};

struct Move {
    int fromX, fromY;
    Board_type from_time;
    int toX, toY;
    Board_type to_time;
};

struct Two_moves {
    int fromX, fromY;
    Board_type from_time;
    int toX, toY;
    Board_type to_time;
    int endX, endY;
    Board_type end_time;
};
struct Whole_move {
    Two_moves moves;
    Board_type new_mark;
};


bool is_it_on_board(int i, int j) {
    return i >= 0 && j >= 0 && i < 4 && j < 4;
}

vector<Move> insert_move(vector<Move>& these_moves, vector<Move>& to_those_moves) {
    vector<Move> answer;
    for (int i =0; i < these_moves.size(); i++) {
        answer.push_back(these_moves[i]);
    }
    for (int i =0; i < to_those_moves.size(); i++) {
        answer.push_back(to_those_moves[i]);
    }
    return answer;
}

class Board {
public:
    vector<vector<Piece>> board;
    Board_type board_type;
    bool white_mark;
    bool black_mark;

    Board(Board_type type, bool White_mark, bool Black_mark) {
        board_type = type;
        white_mark = White_mark;
        black_mark = Black_mark;
        board.resize(4);
        for (auto& row : board) {
            row.resize(4);
        }
        board[0][0] = {PieceType::Piece, Color::White};
        board[3][3] = {PieceType::Piece, Color::Black};
    }
    vector<pair<int, int>> find_x_and_y(Color color) {
        vector<pair<int, int>> x_and_y;
        for (int i = 0; i < board.size(); i++) {
            for (int j = 0; j < board[0].size(); j++) {
                if (board[i][j].type == PieceType::Piece && board[i][j].color == color) {
                    x_and_y.push_back({j, i});
                }
            }
        }
        return x_and_y;
    }

    vector<Move> moves(Color color, pair<int, int> x_and_y) {
        vector<Move> moves;
        int x = x_and_y.first;
        int y = x_and_y.second;
        vector<int>deltas = {1, 0, -1, 0, 1};
        for(int i = 0; i < deltas.size()-1; i++) {
            int new_x = x + deltas[i];
            int new_y = y + deltas[i+1];
            if (is_it_on_board(new_x, new_y) && (board[new_x][new_y].type != PieceType::Piece || board[new_x][new_y].type == PieceType::Piece && board[new_x][new_y].color != color)) {
                moves.push_back({ x, y, board_type, new_x, new_y, board_type});
            }
        }
        return moves;
    }
};

class Game {
public:
    Board past{Board_type::Past, true, false};
    Board present{Board_type::Present, false, false};
    Board future{Board_type::Future, false, true};
    int count_loss_white = 0;
    int count_remaining_white = 4;
    int count_loss_black = 0;
    int count_remaining_black = 4;

    void print_game() {
        cout << "     Past        Present      Future\n";
        for (int i = 0; i < 4; i++) {
            cout << "    ";
            for (int j = 0; j < 4; j++) {
                if (past.board[i][j].type == PieceType::Empty) {
                    cout << ". ";
                } else if (past.board[i][j].color == Color::White) {
                    cout << "W ";
                } else if (past.board[i][j].color == Color::Black) {
                    cout << "B ";
                }
            }
            cout << "  |  ";
            for (int j = 0; j < 4; j++) {
                if (present.board[i][j].type == PieceType::Empty) {
                    cout << ". ";
                } else if (present.board[i][j].color == Color::White) {
                    cout << "W ";
                } else if (present.board[i][j].color == Color::Black) {
                    cout << "B ";
                }
            }
            cout << "  |  ";
            for (int j = 0; j < 4; j++) {
                if (future.board[i][j].type == PieceType::Empty) {
                    cout << ". ";
                } else if (future.board[i][j].color == Color::White) {
                    cout << "W ";
                } else if (future.board[i][j].color == Color::Black) {
                    cout << "B ";
                }
            }
            cout << "\n";
        }
        string W_mark;
        if (past.white_mark) {
            W_mark = "     W mark                               ";
        } else if (present.white_mark) {
            W_mark = "                 W mark               ";
        } else if (future.white_mark) {
            W_mark = "                              W mark";
        }
        string B_mark;
        if (past.black_mark) {
            B_mark = "     B mark                               ";
        } else if (present.black_mark) {
            B_mark = "                 B mark               ";
        } else if (future.black_mark) {
            B_mark = "                              B mark";
        }
        string merge = {};
        for(int i = 0; i < max(W_mark.size(), B_mark.size()); i++) {
            if (i < min(W_mark.size(), B_mark.size())) {
                if (W_mark[i] == ' ' && B_mark[i] == ' ') {
                    merge.push_back(' ');
                } else if (W_mark[i] != ' ' && B_mark[i] == ' ') {
                    merge.push_back(W_mark[i]);
                } else if (W_mark[i] == ' ' && B_mark[i] != ' ') {
                    merge.push_back(B_mark[i]);
                } else if (W_mark[i] == 'W' && B_mark[i] == 'B') {
                    merge.push_back('W');
                    merge.push_back('&');
                    merge.push_back('B');
                } else if (W_mark[i] == 'm' && B_mark[i] == 'm') {
                    merge.push_back('m');
                } else if (W_mark[i] == 'a' && B_mark[i] == 'a') {
                    merge.push_back('a');
                } else if (W_mark[i] == 'r' && B_mark[i] == 'r') {
                    merge.push_back('r');
                } else if (W_mark[i] == 'k' && B_mark[i] == 'k') {
                    merge.push_back('k');
                }
        }
    }
        for(auto chr : merge) {
            cout << chr;
        }
        cout << "\n";
    }

    vector<Move> allmoves(Color color, Board_type mark, vector<pair<int, int>> x_and_y_vector) {
        int remaining = 0;
        if (color == Color::White) {
            remaining = count_remaining_white;
        } else if (color == Color::Black) {
            remaining = count_remaining_black;
        }
        

        vector<Move> allmoves;
        if (mark == Board_type::Past) {
            for(auto x_and_y : x_and_y_vector) {
                vector<Move> insert_this = past.moves(color, x_and_y);
                allmoves = insert_move(insert_this, allmoves);
                int x = x_and_y.first;
                int y = x_and_y.second;
                if (present.board[x][y].type != PieceType::Piece) {
                    allmoves.push_back({x, y, Board_type::Past, x, y, Board_type::Present});
                }
            }
        }
        if (mark == Board_type::Present) {

            for(auto x_and_y : x_and_y_vector) {
                vector<Move> insert_this = present.moves(color, x_and_y); 
                allmoves = insert_move(insert_this, allmoves);
                int x = x_and_y.first;
                int y = x_and_y.second;
                if (past.board[x][y].type != PieceType::Piece && remaining != 0) {
                    allmoves.push_back({x, y, Board_type::Present, x, y, Board_type::Past});
                }
                if (future.board[x][y].type != PieceType::Piece) {
                    allmoves.push_back({x, y, Board_type::Present, x, y, Board_type::Future});
                }
            }
        }
        if (mark == Board_type::Future) {
            for(auto x_and_y : x_and_y_vector) {
                vector<Move> insert_this = future.moves(color, x_and_y);
                allmoves = insert_move(insert_this, allmoves);
                int x = x_and_y.first;
                int y = x_and_y.second;
                if (present.board[x][y].type != PieceType::Piece && remaining != 0) {
                    allmoves.push_back({x, y, Board_type::Future, x, y, Board_type::Present});
                }
            }
        }
        return allmoves;
    }

    vector<Two_moves> two_moves(Color color) {
        vector<pair<int, int>> x_and_y;
        int remaining = 0;
        Board_type mark;
        if (color == Color::White) {
            remaining = count_remaining_white;
            if (past.white_mark) {
                mark = Board_type::Past;
            } else if (present.white_mark) {
                mark = Board_type::Present;
            } else if (future.white_mark) {
                mark = Board_type::Future;
            }
        } else if (color == Color::Black) {
            remaining = count_remaining_black;
            if (past.black_mark) {
                mark = Board_type::Past;
            } else if (present.black_mark) {
                mark = Board_type::Present;
            } else if (future.black_mark) {
                mark = Board_type::Future;
            }
        }
        if (mark == Board_type::Past) {
            x_and_y = past.find_x_and_y(color);
        } else if (mark == Board_type::Present) {
            x_and_y = present.find_x_and_y(color);
        } else if (mark == Board_type::Future) {
            x_and_y = future.find_x_and_y(color);
        }
        vector<Move> moves = allmoves(color, mark, x_and_y); 
        vector<Two_moves> two_moves;
        for(auto move : moves) {
            vector<Move> second_moves = allmoves(color, move.to_time, {{move.toX, move.toY}});
            for (auto second_move : second_moves) {
                two_moves.push_back({move.fromX, move.fromY, move.from_time, move.toX, move.toY, move.to_time, second_move.toX, second_move.toY, second_move.to_time});
            }
        }
        return two_moves;

    }

    vector<Whole_move> generate_moves(Color color) {
        vector<Two_moves> Two_moves = two_moves(color);
        vector<Whole_move> all_possible_moves = {};
        Board_type mark = Two_moves[0].from_time;
        if (mark != Board_type::Past) {
            for(auto two_move: Two_moves) {
                all_possible_moves.push_back({two_move, Board_type::Past});
            }
        }
        if (mark != Board_type::Present) {
            for(auto two_move: Two_moves) {
                all_possible_moves.push_back({two_move, Board_type::Present});
            }
        }
        if (mark != Board_type::Future) {
            for(auto two_move: Two_moves) {
                all_possible_moves.push_back({two_move, Board_type::Future});
            }
        }
        return all_possible_moves;
    }
    void make_one_move(int fromX, int fromY, Board_type from_time, int toX, int toY, Board_type to_time, Board_type current_time) {
        if (current_time == Board_type::Past) {
            Piece destination_square = past.board[toX][toY];
            if (from_time == to_time) {
                if (destination_square.type == PieceType::Empty) {
                    past.board[toX][toY] = past.board[fromX][fromY];
                    past.board[fromX][fromY].type = PieceType::Empty;
                } else if (destination_square.type == PieceType::Piece) {
                    int delta_x = toX - fromX;
                    int delta_y = toY - fromY;
                    if (!is_it_on_board(toX+delta_x, toY+delta_y)) {
                        past.board[toX][toY] = past.board[fromX][fromY];
                        past.board[fromX][fromY].type = PieceType::Empty;
                    }
                    Piece behind_destination_square = past.board[toX+delta_x][toY+delta_y];
                    if (behind_destination_square.type == PieceType::Empty) {
                        past.board[toX+delta_x][toY+delta_y] = past.board[toX][toY];
                        past.board[toX][toY] = past.board[fromX][fromY];
                        past.board[fromX][fromY].type = PieceType::Empty;
                    } else if (behind_destination_square.color == destination_square.color) {
                        past.board[toX][toY] = past.board[fromX][fromY];
                        past.board[fromX][fromY].type = PieceType::Empty;
                        past.board[toX+delta_x][toY+delta_y].type = PieceType::Empty;
                    } else {
                        past.board[toX][toY] = past.board[fromX][fromY];
                        past.board[fromX][fromY].type = PieceType::Empty;
                    }
                }
            } else {
                present.board[toX][toY] = past.board[fromX][fromY];
                past.board[fromX][fromY].type = PieceType::Empty;
            }
        }

        if (current_time == Board_type::Present) {
            Piece destination_square = present.board[toX][toY];
            if (from_time == to_time) {
                if (destination_square.type == PieceType::Empty) {
                    present.board[toX][toY] = past.board[fromX][fromY];
                    present.board[fromX][fromY].type = PieceType::Empty;
                } else if (destination_square.type == PieceType::Piece) {
                    int delta_x = toX - fromX;
                    int delta_y = toY - fromY;
                    if (!is_it_on_board(toX+delta_x, toY+delta_y)) {
                        present.board[toX][toY] = present.board[fromX][fromY];
                        present.board[fromX][fromY].type = PieceType::Empty;
                    }
                    Piece behind_destination_square = present.board[toX+delta_x][toY+delta_y];
                    if (behind_destination_square.type == PieceType::Empty) {
                        present.board[toX+delta_x][toY+delta_y] = present.board[toX][toY];
                        present.board[toX][toY] = present.board[fromX][fromY];
                        present.board[fromX][fromY].type = PieceType::Empty;
                    } else if (behind_destination_square.color == destination_square.color) {
                        present.board[toX][toY] = present.board[fromX][fromY];
                        present.board[fromX][fromY].type = PieceType::Empty;
                        present.board[toX+delta_x][toY+delta_y].type = PieceType::Empty;
                    } else {
                        present.board[toX][toY] = past.board[fromX][fromY];
                        present.board[fromX][fromY].type = PieceType::Empty;
                    }
                }
            } else if (to_time == Board_type::Future) {
                future.board[toX][toY] = present.board[fromX][fromY];
                present.board[fromX][fromY].type = PieceType::Empty;
            } else {
                past.board[toX][toY] = present.board[fromX][fromY];
                if (present.board[fromX][fromY].color == Color::White) {
                    count_remaining_white--;
                } else {
                    count_remaining_black--;
                }
            }
        }

        if (current_time == Board_type::Future) {
            Piece destination_square = future.board[toX][toY];
            if (from_time == to_time) {
                if (destination_square.type == PieceType::Empty) {
                    future.board[toX][toY] = future.board[fromX][fromY];
                    future.board[fromX][fromY].type = PieceType::Empty;
                } else if (destination_square.type == PieceType::Piece) {
                    int delta_x = toX - fromX;
                    int delta_y = toY - fromY;
                    if (!is_it_on_board(toX+delta_x, toY+delta_y)) {
                        future.board[toX][toY] = future.board[fromX][fromY];
                        future.board[fromX][fromY].type = PieceType::Empty;
                    }
                    Piece behind_destination_square = future.board[toX+delta_x][toY+delta_y];
                    if (behind_destination_square.type == PieceType::Empty) {
                        future.board[toX+delta_x][toY+delta_y] = future.board[toX][toY];
                        future.board[toX][toY] = future.board[fromX][fromY];
                        future.board[fromX][fromY].type = PieceType::Empty;
                    } else if (behind_destination_square.color == destination_square.color) {
                        future.board[toX][toY] = future.board[fromX][fromY];
                        future.board[fromX][fromY].type = PieceType::Empty;
                        future.board[toX+delta_x][toY+delta_y].type = PieceType::Empty;
                    } else {
                        future.board[toX][toY] = past.board[fromX][fromY];
                        future.board[fromX][fromY].type = PieceType::Empty;
                    }
                }
            } else {
                present.board[toX][toY] = future.board[fromX][fromY];
                if (future.board[fromX][fromY].color == Color::White) {
                    count_remaining_white--;
                } else {
                    count_remaining_black--;
                }
            }
        }
        
    }

    void make_move(Whole_move move) {
        int fromX = move.moves.fromX;
        int fromY = move.moves.fromY;
        int toX = move.moves.toX;
        int toY = move.moves.toY;
        int endX = move.moves.endX;
        int endY = move.moves.endY;
        Board_type from_time = move.moves.from_time;
        Board_type to_time = move.moves.to_time;
        Board_type end_time = move.moves.end_time;
        make_one_move(fromX, fromY, from_time, toX, toY, to_time, from_time);
        make_one_move(toX, toY, to_time, endX, endY, end_time, to_time);
        Color color;
        if (from_time == Board_type::Past) {
            color = past.board[fromX][fromY].color;
        } else if (from_time == Board_type::Present) {
            color = present.board[fromX][fromY].color;
        } else if (from_time == Board_type::Future) {
            color = future.board[fromX][fromY].color;
        }
        if (color == Color::White) {
            past.white_mark = false;
            present.white_mark = false;
            future.white_mark = false;
            if (move.new_mark == Board_type::Past) {
                past.white_mark = true;
            } else if (move.new_mark == Board_type::Present) {
                present.white_mark = true;
            } else {
                future.white_mark = true;
            }
        } else {
            past.black_mark = false;
            present.black_mark = false;
            future.black_mark = false;
            if (move.new_mark == Board_type::Past) {
                past.black_mark = true;
            } else if (move.new_mark == Board_type::Present) {
                present.black_mark = true;
            } else {
                future.black_mark = true;
            }
        }
    }

    void undo_make_one_move(int fromX, int fromY, Board_type from_time, Piece from_piece, Color from_color, int toX, int toY, Board_type to_time, Piece to_piece, Color to_color, Board_type current_time) {
        
    }

    void undo_make_move(Whole_move move) {

    }

    
};

int main() {
    Game game;
    game.print_game();
    cout << "po ruchu:\n";
    game.make_move({0, 0, Board_type::Past, 1, 0, Board_type::Past, 1, 1, Board_type::Past, Board_type::Present});
    game.print_game();
    vector<Whole_move> moves = game.generate_moves(Color::Black);
    cout << "\n\n\n";
    for(int i = 1; i <= moves.size(); i++) {
        int fromX = moves[i-1].moves.fromX;
        int fromY = moves[i-1].moves.fromY;
        int toX = moves[i-1].moves.toX;
        int toY = moves[i-1].moves.toY;
        int endX = moves[i-1].moves.endX;
        int endY = moves[i-1].moves.endY;
        string from_time;
        if (moves[i-1].moves.from_time == Board_type::Past) {
            from_time = "Past";
        } else if (moves[i-1].moves.from_time == Board_type::Present) {
            from_time = "Present";
        } else if (moves[i-1].moves.from_time == Board_type::Future) {
            from_time = "Future";
        }
        string to_time;
        if (moves[i-1].moves.to_time == Board_type::Past) {
            to_time = "Past";
        } else if (moves[i-1].moves.to_time == Board_type::Present) {
            to_time = "Present";
        } else if (moves[i-1].moves.to_time == Board_type::Future) {
            to_time = "Future";
        }
        string end_time;
        if (moves[i-1].moves.end_time == Board_type::Past) {
            end_time = "Past";
        } else if (moves[i-1].moves.end_time == Board_type::Present) {
            end_time = "Present";
        } else if (moves[i-1].moves.end_time == Board_type::Future) {
            end_time = "Future";
        }
        string new_mark;
        if (moves[i-1].new_mark == Board_type:: Past) {
            new_mark = "Past";
        } else if (moves[i-1].new_mark == Board_type::Present) {
            new_mark = "Present";
        } else if (moves[i-1].new_mark == Board_type::Future) {
            new_mark = "Future";
        }
        cout << i << ". (" << fromX << ", " << fromY << ", time=" << from_time << ")  ->  " << "(" << toX << ", " << toY << ", time=" << to_time << ")" << "   ->  " << "(" << endX << ", " << endY << ", time=" << end_time << "), new_mark= " << new_mark << "\n";
    }
}


// struct Move {
//     int fromX, fromY;
//     Board_type from_time;
//     int toX, toY;
//     Board_type to_time;
// };