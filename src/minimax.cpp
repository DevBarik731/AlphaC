#include "minimax.hpp"
#include "evaluation/evaluate.hpp"
#include<algorithm>
void apply_move(Board &v,const vector<int> &move)
{
    int x1=move[0],y1=move[1];
    int x2=move[2],y2=move[3];

    int piece=v.board[x1][y1];
    int captured=v.board[x2][y2];

    // Revoke castling rights if an original rook is captured
    if(captured==WHITE_ROOK && x2==7)
    {
        if(y2==0) v.whiteLeftRook=true;
        if(y2==7) v.whiteRightRook=true;
    }
    if(captured==BLACK_ROOK && x2==0)
    {
        if(y2==0) v.blackLeftRook=true;
        if(y2==7) v.blackRightRook=true;
    }

    v.board[x2][y2]=piece;
    v.board[x1][y1]=EMPTY;

    // Castling
    if(abs(piece)==6)
    {
        if(abs(y2-y1)==2)
        {
            if(y2>y1)
            {
                v.board[x1][5]=v.board[x1][7];
                v.board[x1][7]=EMPTY;

                if(piece>0) v.whiteRightRook=true;
                else v.blackRightRook=true;
            }
            else
            {
                v.board[x1][3]=v.board[x1][0];
                v.board[x1][0]=EMPTY;

                if(piece>0) v.whiteLeftRook=true;
                else v.blackLeftRook=true;
            }

            if(piece>0) v.whiteHasCastled=true;
            else v.blackHasCastled=true;
        }

        if(piece>0)
        {
            v.whiteKingPos={x2,y2};
            v.whiteKingMoved=true;
        }
        else
        {
            v.blackKingPos={x2,y2};
            v.blackKingMoved=true;
        }
    }

    // Rook movement
    if(piece==WHITE_ROOK)
    {
        if(x1==7 && y1==0) v.whiteLeftRook=true;
        if(x1==7 && y1==7) v.whiteRightRook=true;
    }
    if(piece==BLACK_ROOK)
    {
        if(x1==0 && y1==0) v.blackLeftRook=true;
        if(x1==0 && y1==7) v.blackRightRook=true;
    }

    if(abs(piece)==1)
        promote_pawn(v,x2,y2);
}
void rook_moves(Board &v,int x_king,int y_king,int x,int y,vector<vector<int>> &ds){
    for(int i=0;i<4;i++){
        int a=x;
        int b=y;
        while(true){
            a+=hor[i];
            b+=ver[i];
            if(a>=0 && b>=0 && a<8 && b<8){
                if(validate(v,x,y,a,b,x_king,y_king)) ds.push_back({x,y,a,b});
                if(v.board[a][b]) break;
            }
            else break;
        }
    }
}
void bishop_moves(Board &v,int x_king,int y_king,int x,int y,vector<vector<int>> &ds){
    for(int i=0;i<4;i++){
        int a=x;
        int b=y;
        while(true){
            a+=dig_x[i];
            b+=dig_y[i];
            if(a>=0 && b>=0 && a<8 && b<8){
                if(validate(v,x,y,a,b,x_king,y_king)) ds.push_back({x,y,a,b});
                if(v.board[a][b]) break;
            }
            else break;
        }
    }
}
void queen_moves(Board &v,int x_king,int y_king,int x,int y,vector<vector<int>> &ds){
    bishop_moves(v,x_king,y_king,x,y,ds);
    rook_moves(v,x_king,y_king,x,y,ds);
}
void knight_moves(Board &v,int x_king,int y_king,int x,int y,vector<vector<int>> &ds){
    for(int i=0;i<8;i++){
        int a=x+knight_x[i];
        int b=y+knight_y[i];
        if(a>=0 && b>=0 && a<8 && b<8){
            if(validate(v,x,y,a,b,x_king,y_king)) ds.push_back({x,y,a,b});
        }
    }
}
void king_moves(Board &v,int x_king,int y_king,int x,int y,vector<vector<int>> &ds){
    for(int i=0;i<4;i++){
        int a=x+hor[i];
        int b=y+ver[i];
        if(a>=0 && b>=0 && a<8 && b<8){
            if(validate(v,x,y,a,b,x_king,y_king)) ds.push_back({x,y,a,b});
        }
    }
    for(int i=0;i<4;i++){
        int a=x+dig_x[i];
        int b=y+dig_y[i];
        if(a>=0 && b>=0 && a<8 && b<8){
            if(validate(v,x,y,a,b,x_king,y_king)) ds.push_back({x,y,a,b});
        }
    }
    if(validate(v,x,y,x,y+2,x_king,y_king)==3)
    ds.push_back({x,y,x,y+2});

    if(validate(v,x,y,x,y-2,x_king,y_king)==3)
        ds.push_back({x,y,x,y-2});
}
void pawn_moves(Board &v,int x_king,int y_king,int x,int y,vector<vector<int>> &ds){
    int step;
    if(v.board[x_king][y_king]>0) step=-1;
    else step=1;
    int a;
    int b;
    a=x+step;
    b=y;
    if(a>=0 && b>=0 && a<8 && b<8){
        if(validate(v,x,y,a,b,x_king,y_king)) ds.push_back({x,y,a,b});
    }
    a=x+2*step;
    b=y;
    if(a>=0 && b>=0 && a<8 && b<8){
        if(validate(v,x,y,a,b,x_king,y_king))ds.push_back({x,y,a,b});
    }
    a=x+step;
    b=y-1;
    if(a>=0 && b>=0 && a<8 && b<8){
        if(validate(v,x,y,a,b,x_king,y_king))ds.push_back({x,y,a,b});
    }
    a=x+step;
    b=y+1;
    if(a>=0 && b>=0 && a<8 && b<8){
        if(validate(v,x,y,a,b,x_king,y_king))ds.push_back({x,y,a,b});
    }
}


//function to generate all legal moves
// flag=1 white
// flag=-1 black
vector<vector<int>> generateMoves(Board &v,int x_king,int y_king){
    vector<vector<int>> moves;
    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            if(v.board[i][j]*v.board[x_king][y_king]>0){
                int tp=abs(v.board[i][j]);
                if(tp==1) pawn_moves(v,x_king,y_king,i,j,moves);
                else if(tp==2) rook_moves(v,x_king,y_king,i,j,moves);
                else if(tp==3) knight_moves(v,x_king,y_king,i,j,moves);
                else if(tp==4) bishop_moves(v,x_king,y_king,i,j,moves);
                else if(tp==5) queen_moves(v,x_king,y_king,i,j,moves);
                else if(tp==6) king_moves(v,x_king,y_king,i,j,moves);
            }
        }
    }
    return moves;
}

int minimax(Board &v,int depth,int alpha,int beta,int player)
{   
    int white_king_x = -1, white_king_y = -1;
    int black_king_x = -1, black_king_y = -1;

    for(int i = 0; i < 8; i++) {
        for(int j = 0; j < 8; j++) {
            if(v.board[i][j] == 6) {
                white_king_x = i;
                white_king_y = j;
            }
            else if(v.board[i][j] == -6) {
                black_king_x = i;
                black_king_y = j;
            }
        }
    }

    if (white_king_x == -1) return -100000000;
    if (black_king_x == -1) return 100000000; 
    
    if(depth==0)
        return evaluate(v);

    vector<vector<int>> moves;
    if(player==1) moves=generateMoves(v,white_king_x,white_king_y);
    if(player==-1) moves=generateMoves(v,black_king_x,black_king_y);

    if(moves.empty())
        return evaluate(v);
    
        sort(moves.begin(), moves.end(),[&](const auto& a, const auto& b){
            int victimA = abs(v.board[a[2]][a[3]]);
            int victimB = abs(v.board[b[2]][b[3]]);

            bool captureA = victimA > 0;
            bool captureB = victimB > 0;

            if(captureA != captureB)
                return captureA;   // captures first

            if(captureA) // both captures
            {
                if(victimA != victimB)
                    return victimA > victimB;

                int attackerA = abs(v.board[a[0]][a[1]]);
                int attackerB = abs(v.board[b[0]][b[1]]);

                return attackerA < attackerB;
            }

            return false; // both quiet moves
        });

    if(player==1)
    {
        // WHITE -> MAX
        int best=-1000000000;

        for(auto &move:moves)
        {
            Board old=v;
            apply_move(v,move);
            int score=minimax(v,depth-1,alpha,beta,-player);
            v=old;
            best=max(best,score);
            alpha=max(alpha,best);
            if(beta<=alpha) break;
            }

        return best;
    }
    else
    {
        // BLACK -> MIN
            int best=1000000000;

    for(auto &move:moves)
    {
        Board old=v;

        apply_move(v,move);

        int score=minimax(v,depth-1,alpha,beta,-player);

        v=old;

        best=min(best,score);

        beta=min(beta,best);

        if(beta<=alpha) break;
    }

        return best;
    }
}
bool is_castling(Board &v,vector<int> &move)
{
    int piece=v.board[move[0]][move[1]];

    return abs(piece)==6 &&
           move[0]==move[2] &&
           abs(move[3]-move[1])==2;
}
vector<int> best_move(Board &v,int x_king,int y_king)
{
    cout << "AI: generating moves..." << endl;

    vector<vector<int>> moves=generateMoves(v,x_king,y_king);
    for(auto &move:moves)
    {
        if(is_castling(v,move))
            cout<<"CASTLING GENERATED: "
                <<move[0]<<","<<move[1]<<" -> "
                <<move[2]<<","<<move[3]<<endl;
    }
    cout << "AI: moves = " << moves.size() << endl;

    if(moves.empty())
        return {};

    vector<int> bestMove=moves[0];
    int bestScore=1000000000;
    int alpha=-1000000000;
    int beta=1000000000;
    int cnt=0;

    for(auto &move:moves)
    {
        cout << "AI: testing move " << ++cnt << "/" << moves.size() << endl;

        Board old=v;

        apply_move(v,move);

        int score=minimax(v,3,alpha,beta,1);

        v=old;

        cout << "    score = " << score << endl;

        if(score<bestScore)
        {
            bestScore=score;
            bestMove=move;
        }

        beta=min(beta,bestScore);
    }

    cout << "AI: selected move, score = " << bestScore << endl;

    return bestMove;
}