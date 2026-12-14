#include "src/validate.hpp"
#include "src/minimax.hpp"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include <map>

using namespace std;
sf::Font font;
// enum Piece {
//     EMPTY = 0,
//     BLACK_PAWN=-1,
//     BLACK_ROOK=-2,
//     BLACK_KNIGHT=-3,
//     BLACK_BISHOP=-4,
//     BLACK_QUEEN=-5,
//     BLACK_KING=-6,
//     WHITE_PAWN = 1,
//     WHITE_ROOK=2,
//     WHITE_KNIGHT=3,
//     WHITE_BISHOP=4,
//     WHITE_QUEEN=5,
//     WHITE_KING=6
// };
string getTextureName(int piece)
{
    switch (piece)
    {
        case BLACK_PAWN:   return "texture/B_pawn.png";
        case BLACK_ROOK:   return "texture/B_rook.png";
        case BLACK_KNIGHT: return "texture/B_knight.png";
        case BLACK_BISHOP: return "texture/B_bishop.png";
        case BLACK_QUEEN:  return "texture/B_queen.png";
        case BLACK_KING:   return "texture/B_king.png";
        case WHITE_PAWN:   return "texture/W_pawn.png";
        case WHITE_ROOK:   return "texture/W_rook.png";
        case WHITE_KNIGHT: return "texture/W_knight.png";
        case WHITE_BISHOP: return "texture/W_bishop.png";
        case WHITE_QUEEN:  return "texture/W_queen.png";
        case WHITE_KING:   return "texture/W_king.png";
    }
    return "";
}
bool isWhite(int piece)
{
    return piece == WHITE_PAWN ||
           piece == WHITE_ROOK ||
           piece == WHITE_KNIGHT ||
           piece == WHITE_BISHOP ||
           piece == WHITE_QUEEN ||
           piece == WHITE_KING;
}
bool isBlack(int piece)
{
    return piece == BLACK_PAWN ||
           piece == BLACK_ROOK ||
           piece == BLACK_KNIGHT ||
           piece == BLACK_BISHOP ||
           piece == BLACK_QUEEN ||
           piece == BLACK_KING;
}
int main()
{
                                // castling tests
//     #ifdef CASTLING_TEST
//     Board test;

//     for(int i=0;i<8;i++)
//         for(int j=0;j<8;j++)
//             test.board[i][j]=EMPTY;

//     test.board[0][0]=BLACK_ROOK;
//     test.board[0][4]=BLACK_KING;
//     test.board[0][7]=BLACK_ROOK;

//     test.board[7][0]=WHITE_ROOK;
//     test.board[7][4]=WHITE_KING;
//     test.board[7][7]=WHITE_ROOK;

//     test.whiteKingPos={7,4};
//     test.blackKingPos={0,4};

//     test.whiteKingMoved=false;
//     test.blackKingMoved=false;
//     test.whiteLeftRook=false;
//     test.whiteRightRook=false;
//     test.blackLeftRook=false;
//     test.blackRightRook=false;

//     test.whiteHasCastled=false;
//     test.blackHasCastled=false;

//     auto blackMoves=generateMoves(test,0,4);
//     auto whiteMoves=generateMoves(test,7,4);

//     bool bks=false,bqs=false,wks=false,wqs=false;

//     for(auto &m:blackMoves)
//     {
//         if(m==vector<int>{0,4,0,6}) bks=true;
//         if(m==vector<int>{0,4,0,2}) bqs=true;
//     }

//     for(auto &m:whiteMoves)
//     {
//         if(m==vector<int>{7,4,7,6}) wks=true;
//         if(m==vector<int>{7,4,7,2}) wqs=true;
//     }

//     cout<<boolalpha;
//     cout<<"Black kingside: "<<bks<<endl;
//     cout<<"Black queenside: "<<bqs<<endl;
//     cout<<"White kingside: "<<wks<<endl;
//     cout<<"White queenside: "<<wqs<<endl;

//     bool passed=bks && bqs && wks && wqs;

//     cout<<"\nCASTLING GENERATION: "
//         <<(passed?"PASS":"FAIL")<<endl;

//     return passed?0:1;
// #endif

    Board a;
    sf::RenderWindow window(
        sf::VideoMode({480, 480}),
        "Chess Board"
    );
    map<int, sf::Texture> textures;
    vector<int> pieces = {
        BLACK_PAWN,
        BLACK_ROOK,
        BLACK_KNIGHT,
        BLACK_BISHOP,
        BLACK_QUEEN,
        BLACK_KING,
        WHITE_PAWN,
        WHITE_ROOK,
        WHITE_KNIGHT,
        WHITE_BISHOP,
        WHITE_QUEEN,
        WHITE_KING
    };
    if(!font.openFromFile("./fonts/DejaVuSans-Bold.ttf"))
    {
        cerr << "Failed to load font\n";
        return 1;
    }

    sf::Text winText(font);
    winText.setCharacterSize(50);
    winText.setFillColor(sf::Color::White);
    for (int piece : pieces)
    {
        sf::Texture texture;

        string filename = getTextureName(piece);

        if (!texture.loadFromFile(filename))
        {
            cerr << "Failed to load: " << filename << endl;
            return 1;
        }
        textures[piece] = texture;
    }
    bool selected = false;

    int selectedRow = -1;
    int selectedCol = -1;
    bool whiteTurn = true;
    bool calculatingAI = false;
    while (window.isOpen())
    {
        int whiteState = game_end(a, a.whiteKingPos.first, a.whiteKingPos.second);
int blackState = game_end(a, a.blackKingPos.first, a.blackKingPos.second);

// Check for Stalemate on EITHER side
if(whiteState == 2 || blackState == 2)
{
    cout << "STALEMATE!" << endl;
    winText.setString("STALEMATE!");
    window.clear();
    window.draw(winText);
    window.display();
    sf::sleep(sf::seconds(10));
    window.close();
    break;
}

// Check if White is checkmated
if(whiteState == 1)
{   
    cout << "BLACK WINS!" << endl;
    winText.setString("BLACK WINS!");
    window.clear();
    window.draw(winText);
    window.display();
    sf::sleep(sf::seconds(10));
    window.close();
    break;
}

// Check if Black is checkmated
if (blackState == 1)
{
    cout << "WHITE WINS!" << endl;
    winText.setString("WHITE WINS!");
    window.clear();
    window.draw(winText);
    window.display();
    sf::sleep(sf::seconds(10));
    window.close();
    break;
}
        while (const optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            if (const auto* mouse =
                    event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mouse->button != sf::Mouse::Button::Left)
                    continue;

                int mouseX = mouse->position.x;
                int mouseY = mouse->position.y;
                if (mouseX < 0 || mouseX >= 480 ||
                    mouseY < 0 || mouseY >= 480)
                    continue;

                int row = mouseY / 60;
                int col = mouseX / 60;
                if (!selected)
                {
                    int piece = a.board[row][col];

                    if (piece == EMPTY)
                        continue;

                    if (whiteTurn && !isWhite(piece))
                        continue;

                    if (!whiteTurn && !isBlack(piece))
                        continue;

                    selected = true;

                    selectedRow = row;
                    selectedCol = col;

                    cout << "Selected: "
                         << row << " "
                         << col << endl;
                }

                else
                {
                    if (row == selectedRow &&
                        col == selectedCol)
                    {
                        selected = false;
                        selectedRow = -1;
                        selectedCol = -1;

                        continue;
                    }

                    int destinationPiece = a.board[row][col];

                    if (destinationPiece != EMPTY)
                    {
                        if (whiteTurn && isWhite(destinationPiece))
                        {
                            selectedRow=row;
                            selectedCol=col;
                            continue;
                        }
                        if (!whiteTurn && isBlack(destinationPiece))
                        {
                            selectedRow=row;
                            selectedCol=col;
                            continue;
                        }
                    }
                    int valid;
                    if(whiteTurn)
                    valid = validate(
                        a,
                        selectedRow,
                        selectedCol,
                        row,
                        col,
                        a.whiteKingPos.first,
                        a.whiteKingPos.second
                    );
                    else
                    valid = validate(
                        a,
                        selectedRow,
                        selectedCol,
                        row,
                        col,
                        a.blackKingPos.first,
                        a.blackKingPos.second
                    );
                    if (valid)
                    {
                        cout << "Valid move: "
                             << selectedRow << ","
                             << selectedCol
                             << " -> "
                             << row << ","
                             << col << endl;

                        int piece=a.board[selectedRow][selectedCol];

                        // Revoke castling rights if a rook on its starting square is captured.
                        if(destinationPiece==WHITE_ROOK && row==7)
                        {
                            if(col==0) a.whiteLeftRook=true;
                            if(col==7) a.whiteRightRook=true;
                        }
                        if(destinationPiece==BLACK_ROOK && row==0)
                        {
                            if(col==0) a.blackLeftRook=true;
                            if(col==7) a.blackRightRook=true;
                        }

                        a.board[row][col]=piece;
                        a.board[selectedRow][selectedCol]=EMPTY;

                        if(valid==3)
                        {
                            if(col>selectedCol)
                            {
                                a.board[selectedRow][5]=a.board[selectedRow][7];
                                a.board[selectedRow][7]=EMPTY;
                                if(whiteTurn) a.whiteRightRook=true;
                                else a.blackRightRook=true;
                            }
                            else
                            {
                                a.board[selectedRow][3]=a.board[selectedRow][0];
                                a.board[selectedRow][0]=EMPTY;
                                if(whiteTurn) a.whiteLeftRook=true;
                                else a.blackLeftRook=true;
                            }
                            if(whiteTurn) a.whiteHasCastled=true;
                            else a.blackHasCastled=true;
                        }
                        if(piece==WHITE_KING)
                        {
                            a.whiteKingPos={row,col};
                            a.whiteKingMoved=true;
                        }
                        if(piece==BLACK_KING)
                        {
                            a.blackKingPos={row,col};
                            a.blackKingMoved=true;
                        }
                        if(piece==WHITE_PAWN||piece==BLACK_PAWN)
                        {
                            promote_pawn(a,row,col);
                        }
                        if(piece==WHITE_ROOK)
                        {
                            if(selectedRow==7 && selectedCol==0)
                                a.whiteLeftRook=true;
                            if(selectedRow==7 && selectedCol==7)
                                a.whiteRightRook=true;
                        }
                        if(piece==BLACK_ROOK)
                        {
                            if(selectedRow==0 && selectedCol==0)
                                a.blackLeftRook=true;
                            if(selectedRow==0 && selectedCol==7)
                                a.blackRightRook=true;
                        }
                        whiteTurn = false;
                        calculatingAI=true;

for(int i=0;i<8;i++)
{
    for(int j=0;j<8;j++)
        cout<<a.board[i][j]<<" ";
    cout<<endl;
}
                    }
                    else
                    {
                        cout << "Invalid move\n";
                    }
                    selected = false;

                    selectedRow = -1;
                    selectedCol = -1;
                }
            }
        }


        window.clear();

        for (int r = 0; r < 8; r++)
        {
            for (int c = 0; c < 8; c++)
            {
                sf::RectangleShape square(
                    sf::Vector2f(60.f, 60.f)
                );

                square.setPosition(
                    sf::Vector2f(
                        c * 60.f,
                        r * 60.f
                    )
                );

                if ((r + c) % 2 == 0)
                {
                    square.setFillColor(
                        sf::Color(240, 217, 181)
                    );
                }
                else
                {
                    square.setFillColor(
                        sf::Color(181, 136, 99)
                    );
                }

                if (selected &&
                    r == selectedRow &&
                    c == selectedCol)
                {
                    square.setFillColor(
                        sf::Color(246, 246, 105)
                    );
                }

                window.draw(square);
            }
        }


    if (selected)
    {
        for (int r = 0; r < 8; r++)
        {
            for (int c = 0; c < 8; c++)
            {

                if (r == selectedRow && c == selectedCol)
                continue;

                int destinationPiece = a.board[r][c];

                if (destinationPiece != EMPTY)
                {
                    if (whiteTurn && isWhite(destinationPiece))
                        continue;

                    if (!whiteTurn && isBlack(destinationPiece))
                        continue;
                }
                if (whiteTurn&&validate(
                    a,
                    selectedRow,
                    selectedCol,
                    r,
                    c,a.whiteKingPos.first,a.whiteKingPos.second)||!whiteTurn&&validate(a,
                    selectedRow,
                    selectedCol,
                    r,
                    c,a.blackKingPos.first,a.blackKingPos.second))
                {
                    if (destinationPiece != EMPTY)
                    {
                        sf::CircleShape circle(25.f);

                        circle.setPosition({
                        c * 60.f + 5.f,
                        r * 60.f + 5.f
                        });

                        circle.setFillColor(
                        sf::Color(180, 50, 50, 150)
                        );

                        window.draw(circle);
                }

                    else
                    {
                        sf::CircleShape circle(9.f);

                        circle.setPosition({
                        c * 60.f + 21.f,
                        r * 60.f + 21.f
                        });

                        circle.setFillColor(
                        sf::Color(50, 50, 50, 170)
                        );

                        window.draw(circle);
                }
            }
        }
    }
}


        for (int r = 0; r < 8; r++)
        {
            for (int c = 0; c < 8; c++)
            {
                int piece = a.board[r][c];

                if (piece == EMPTY)
                    continue;

                sf::Sprite sprite(textures[piece]);

                sf::Vector2u size =
                    textures[piece].getSize();

                float scaleX =
                    60.f / size.x;

                float scaleY =
                    60.f / size.y;

                sprite.setScale(
                    sf::Vector2f(scaleX, scaleY)
                );

                sprite.setPosition(
                    sf::Vector2f(
                        c * 60.f,
                        r * 60.f
                    )
                );

                window.draw(sprite);
            }
        }

window.display();

if(!whiteTurn && calculatingAI)
{
    calculatingAI = false;

    int blackKingX=-1;
    int blackKingY=-1;

    for(int i=0;i<8;i++)
    {
        for(int j=0;j<8;j++)
        {
            if(a.board[i][j]==BLACK_KING)
            {
                blackKingX=i;
                blackKingY=j;
            }
        }
    }

    cout << "Calculating black move..." << endl;

    vector<int> move=best_move(a,blackKingX,blackKingY);

    if(move.empty())
    {
        cout << "Black has no legal moves" << endl;
        whiteTurn=true;
    }
    else
    {
        int blackPiece=a.board[move[0]][move[1]];
        int capturedPiece=a.board[move[2]][move[3]];

        // Revoke White's castling rights if the AI captures a rook on its starting square.
        if(capturedPiece==WHITE_ROOK && move[2]==7)
        {
            if(move[3]==0) a.whiteLeftRook=true;
            if(move[3]==7) a.whiteRightRook=true;
        }

        a.board[move[2]][move[3]]=blackPiece;
        a.board[move[0]][move[1]]=EMPTY;

if(blackPiece==BLACK_KING)
{
    a.blackKingPos={move[2],move[3]};
    a.blackKingMoved=true;

    if(abs(move[3]-move[1])==2)
    {
        if(move[3]>move[1])
        {
            a.board[0][5]=a.board[0][7];
            a.board[0][7]=EMPTY;
            a.blackRightRook=true;
        }
        else
        {
            a.board[0][3]=a.board[0][0];
            a.board[0][0]=EMPTY;
            a.blackLeftRook=true;
        }

        a.blackHasCastled=true;
    }
}

        if(blackPiece==BLACK_PAWN)
            promote_pawn(a,move[2],move[3]);

        if(blackPiece==BLACK_ROOK)
        {
            if(move[0]==0 && move[1]==0)
                a.blackLeftRook=true;
            if(move[0]==0 && move[1]==7)
                a.blackRightRook=true;
        }
        cout << "Black moved: "
             << move[0] << "," << move[1]
             << " -> "
             << move[2] << "," << move[3]
             << endl;

        whiteTurn=true;
    }
}
    }

    return 0;
}