#include <algorithm>
#include <bits/stdc++.h>
#include <string>
using namespace std;

#define F(i, n) for (int i = 0; i < n; i++)
#define vi vector<int>
#define ln long long int
#define test int t; cin >> t; while (t--)
#define ll long long

#ifndef ONLINE_JUDGE
#define debug(x) cerr << #x << " -> "; _print(x); cerr << endl
#else
#define debug(x)
#endif

void _print(int a) { cerr << a << " "; }
void _print(long long a) { cerr << a << " "; }
void _print(char a) { cerr << a << " "; }
void _print(string a) { cerr << a << " "; }
void _print(bool a) { cerr << a << " "; }
template <class T, class V> void _print(pair<T, V> p) { cerr << "{"; _print(p.first); cerr << ","; _print(p.second); cerr << "}"; }
template <class T> void _print(vector<T> v) { cerr << "[ "; for (T i : v) { _print(i); cerr << " "; } cerr << "]"; }
template <class T> void _print(set<T> v) { cerr << "[ "; for (T i : v) { _print(i); cerr << " "; } cerr << "]"; }
template <class T> void _print(multiset<T> v) { cerr << "[ "; for (T i : v) { _print(i); cerr << " "; } cerr << "]"; }
template <class T, class V> void _print(map<T, V> v) { cerr << "[ "; for (auto i : v) { _print(i); cerr << " "; } cerr << "]"; }
template <class T> void _print(pair<T, T> p) { cerr << "{"; _print(p.first); cerr << ","; _print(p.second); cerr << "}"; }
template <class T, class V> void _print(multimap<T, V> v) { cerr << "[ "; for (auto i : v) { _print(i); cerr << " "; } cerr << "]"; }
template <class T> void _print(unordered_set<T> v) { cerr << "[ "; for (T i : v) { _print(i); cerr << " "; } cerr << "]"; }
template <class T> void _print(unordered_multiset<T> v) { cerr << "[ "; for (T i : v) { _print(i); cerr << " "; } cerr << "]"; }
template <class T, class V> void _print(unordered_map<T, V> v) { cerr << "[ "; for (auto i : v) { _print(i); cerr << " "; } cerr << "]"; }


class chess{

public:
  vector<vector<vector<string>>> black_all_piece_range;
  vector<vector<vector<string>>> white_all_piece_range;
  chess(): 
    black_all_piece_range(65, vector<vector<string>>(65)),
    white_all_piece_range(65, vector<vector<string>>(65)) {}


  bool white_rook1_move = true;
  bool white_rook2_move = true;

  bool black_rook1_move = true;
  bool black_rook2_move = true;

  map<string, string> black_piece;
  map<string, string> white_piece;
  vector<pair<string, string>> n_pawn_piece;
  vector<pair<string, string>> move_history;


public:
  void set_default_value(){
    black_piece = {
      {"R1","H8"},
      {"N1","G8"}, // G8
      {"B1","F8"}, // F8
      {"K","E8"},
      {"Q","D8"}, // D8
      {"B2","C8"}, // C8
      {"N2","B8"}, // B8
      {"R2","A8"}, // A8
      {"P1","H7"},
      {"P2","G7"},
      {"P3","F7"},
      {"P4","E7"},
      {"P5","D7"},
      {"P6","C7"},
      {"P7","B7"},
      {"P8","A7"}
    }; 


    white_piece = {
      {"R1","A1"}, 
      {"R2","H1"}, // H1
      {"N1","B1"}, // B1
      {"N2","G1"}, // G1
      {"B1","C1"}, // C1
      {"Q","D1"}, // previous D1
      {"K","E1"},
      {"B2","F1"}, // F1
      {"N2","B1"}, // B1
      {"R2","A1"},
      {"P1","A2"}, // change A2-> A4
      {"P2","B2"},
      {"P3","C2"},
      {"P4","D2"},
      {"P5","E2"},
      {"P6","F2"},
      {"P7","G2"},
      {"P8","H2"}
    };
    // White back-rank pieces (row 1)
    white_all_piece_range[1][1].push_back("R1*");
    white_all_piece_range[1][2].push_back("N1*");
    white_all_piece_range[1][3].push_back("B1*");
    white_all_piece_range[1][4].push_back("Q1*");
    white_all_piece_range[1][5].push_back("K1*");
    white_all_piece_range[1][6].push_back("B2*");
    white_all_piece_range[1][7].push_back("N2*");
    white_all_piece_range[1][8].push_back("R2*");

    // White pawns (row 2)
    white_all_piece_range[2][1].push_back("P1*");
    white_all_piece_range[2][2].push_back("P2*");
    white_all_piece_range[2][3].push_back("P3*");
    white_all_piece_range[2][4].push_back("P4*");
    white_all_piece_range[2][5].push_back("P5*");
    white_all_piece_range[2][6].push_back("P6*");
    white_all_piece_range[2][7].push_back("P7*");
    white_all_piece_range[2][8].push_back("P8*");

    // White pawns single move
    white_all_piece_range[3][1].push_back("P1");
    white_all_piece_range[3][2].push_back("P2");
    white_all_piece_range[3][3].push_back("P3");
    white_all_piece_range[3][4].push_back("P4");
    white_all_piece_range[3][5].push_back("P5");
    white_all_piece_range[3][6].push_back("P6");
    white_all_piece_range[3][7].push_back("P7");
    white_all_piece_range[3][8].push_back("P8");

    // White pawns double move
    white_all_piece_range[4][1].push_back("P1");
    white_all_piece_range[4][2].push_back("P2");
    white_all_piece_range[4][3].push_back("P3");
    white_all_piece_range[4][4].push_back("P4");
    white_all_piece_range[4][5].push_back("P5");
    white_all_piece_range[4][6].push_back("P6");
    white_all_piece_range[4][7].push_back("P7");
    white_all_piece_range[4][8].push_back("P8");

    // knight move range initially
    white_all_piece_range[3][1].push_back("N1");
    white_all_piece_range[3][3].push_back("N1");


    white_all_piece_range[3][6].push_back("N1");
    white_all_piece_range[3][8].push_back("N1");



    // Black pawns double move


    black_all_piece_range[5][1].push_back("P1");
    black_all_piece_range[5][2].push_back("P2");
    black_all_piece_range[5][3].push_back("P3");
    black_all_piece_range[5][4].push_back("P4");
    black_all_piece_range[5][5].push_back("P5");
    black_all_piece_range[5][6].push_back("P6");
    black_all_piece_range[5][7].push_back("P7");
    black_all_piece_range[5][8].push_back("P8");


    // Black pawn single move
    black_all_piece_range[6][1].push_back("P1");
    black_all_piece_range[6][2].push_back("P2");
    black_all_piece_range[6][3].push_back("P3");
    black_all_piece_range[6][4].push_back("P4");
    black_all_piece_range[6][5].push_back("P5");
    black_all_piece_range[6][6].push_back("P6");
    black_all_piece_range[6][7].push_back("P7");
    black_all_piece_range[6][8].push_back("P8");

    // Black pawns (row 7)
    black_all_piece_range[7][1].push_back("P1*");
    black_all_piece_range[7][2].push_back("P2*");
    black_all_piece_range[7][3].push_back("P3*");
    black_all_piece_range[7][4].push_back("P4*");
    black_all_piece_range[7][5].push_back("P5*");
    black_all_piece_range[7][6].push_back("P6*");
    black_all_piece_range[7][7].push_back("P7*");
    black_all_piece_range[7][8].push_back("P8*");

    // Black back-rank pieces (row 8)
    black_all_piece_range[8][1].push_back("R1*");
    black_all_piece_range[8][2].push_back("N1*");
    black_all_piece_range[8][3].push_back("B1*");
    black_all_piece_range[8][4].push_back("Q1*");
    black_all_piece_range[8][5].push_back("K1*");
    black_all_piece_range[8][6].push_back("B2*");
    black_all_piece_range[8][7].push_back("N2*");
    black_all_piece_range[8][8].push_back("R2*");  



    // Knight move range
    black_all_piece_range[6][1].push_back("N1");
    black_all_piece_range[6][3].push_back("N1");


    black_all_piece_range[6][6].push_back("N1");
    black_all_piece_range[6][8].push_back("N1");
  }

private:
  void debug_move(vector<vector<vector<string>>> &move_range){
    int n = move_range.size();
    int m = move_range[0].size();
    debug(n);
    debug(m);
    for(int i = 0; i<n; i++){
      for(int j = 0; j<m; j++){
        if(!move_range[i][j].empty() && !move_range[i].empty()){
          cout << "move_range[" << char((j-1) + 'a') << "][" << i << "] -> ";
          debug(move_range[i][j]);
        }
      }
    }
  }



private:
  string findKey(map<string, string>& mp, string target) {
    for (auto &[key, value] : mp) {
      if (value == target) {
        return key;
      }
    }
    return "null"; // Not found
  }

private:
  void  fill_piece_range(vector<string> &loc,string curr_piece,string curr_loc,vector<vector<vector<string>>> &move_range){
    int rank = curr_loc[1] - '0';
    char files = curr_loc[0];

    debug(loc);
    move_range[rank][int((files-'A')+1)].push_back(curr_piece+"*");
    for(auto i : loc){
      int r = i[1] - '0';
      char f = i[0];
      move_range[r][int((f - 'A') + 1)].push_back(curr_piece);
    }}

private:
  void clear_piece(int rank,char files,string curr_piece,vector<vector<vector<string>>> &move_range){
    vector<string>search_v = move_range[rank][int((files-'A')+1)];
    search_v.erase(remove(search_v.begin(), search_v.end(), curr_piece), search_v.end());
  }

private:
  int search_number_of_piece(bool white_turn,map<string,string>& mp,char piece){
    int cnt = 0;
    for(auto i : mp){
      if(i.first[0] == piece){
        cnt++;
      }
    }
    return cnt;
  }


private:
  void print_board(bool white_turn,vector<string> legal_moves = {""}){
    for(int i = 7; i >= 0; i--){
      for(int j = 7; j >= 0; j--){
        int is_white_piece = 1;
        string location = string(1, (char)('H' - j)) + to_string(i + 1);
        string piece = findKey( white_piece, location); // first search in white_piece
        if(piece == "null"){
          is_white_piece = 0;
          piece = findKey( black_piece, location); // search in black_piece
        } 
        if(piece == "null"){
          is_white_piece = -1;
          piece = ",";
        }

        cout << "| " << emojiOfPiece(piece,is_white_piece,legal_moves,location) << "  " ;
      }
      cout << "|"<< endl;
    }
  }


private:
  bool is_valid_move(int rank,char files){
    if(rank <1 || rank >8 || files < 'A' || files > 'H') return false;
    return true;
  }


private:
  string emojiOfPiece(string piece_notation,int white_turn, vector<string> &legal_moves,string location = ""){

    if(!location.empty()){
      for(auto i : legal_moves){
        if(i == location) return "X";
      }
    }
    // Adding White Emoji for game
    if(white_turn == 1){
      if(piece_notation[0]=='P' &&  white_piece[piece_notation] != "X") return "♙";
      else if(piece_notation[0]=='N' && white_piece[piece_notation] != "X") return "♘";
      else if(piece_notation[0]=='B' && white_piece[piece_notation] != "X") return "♗";
      else if(piece_notation[0]=='R' && white_piece[piece_notation] != "X") return "♖";
      else if(piece_notation[0]=='Q' && white_piece[piece_notation] != "X") return "♕";
      else if(piece_notation[0]=='K' && white_piece[piece_notation] != "X") return "♔";

    }else if(white_turn == 0){
      // Adding Black Emoji for game


      if(piece_notation[0]=='P' && black_piece[piece_notation] != "X") return "♟";
      else if(piece_notation[0]=='N' && black_piece[piece_notation] != "X") return "♞";
      else if(piece_notation[0]=='B' && black_piece[piece_notation] != "X") return "♝";
      else if(piece_notation[0]=='R' && black_piece[piece_notation] != "X") return "♜";
      else if(piece_notation[0]=='Q' && black_piece[piece_notation] != "X") return "♛";
      else if(piece_notation[0]=='K' && black_piece[piece_notation] != "X") return "♚";
    }

    return ".";
  }




private:
vector<string> rook_valid_move(string &curr_loc, bool white_turn, string curr_piece = "null"){

    vector<string> ans;
    map<string,string> search_mp = white_turn ? white_piece : black_piece;

    char col = curr_loc[0];
    int row = curr_loc[1]-'0'; // converting to integer

    int rank = row;
    char files = col;

    vector<vector<vector<string>>> move_range;

    if(curr_piece != "null") move_range = white_turn ? white_all_piece_range : black_all_piece_range;

    // up direction
    while(rank <= 8){
        if(rank != row) { // skip current position
            ans.push_back(files + to_string(rank));
            if(curr_piece != "null") clear_piece(rank,files,curr_piece,move_range);
        }

        if(findKey(search_mp,files + to_string(rank+1)) != "null") break;

        if(white_turn){
            if(findKey(black_piece,files + to_string(rank)) != "null") break;
        }else{
            if(findKey(white_piece,files + to_string(rank)) != "null") break;   // FIX 3: was black_piece
        }
        rank++;
    }

    rank = row;
    files = col;

    // down direction
    while(rank >= 1){                                                           // FIX 1: was rank <= 8 (infinite loop)
        if(rank != row) { // skip current position
            ans.push_back(files + to_string(rank));
            if(curr_piece != "null") clear_piece(rank,files,curr_piece,move_range);
        }

        if(findKey(search_mp,files + to_string(rank-1)) != "null") break;

        if(white_turn){
            if(findKey(black_piece,files + to_string(rank)) != "null") break;
        }else{
            if(findKey(white_piece,files + to_string(rank)) != "null") break;
        }
        rank--;
    }

    rank = row;
    files = col;

    // right direction
    while(files <= 'H'){
        if(files != col) { // skip current position                            // FIX 2: was rank != row
            ans.push_back(files + to_string(rank));
            if(curr_piece != "null") clear_piece(rank,files,curr_piece,move_range);
        }

        if(findKey(search_mp,char(files+1) + to_string(rank)) != "null") break;

        if(white_turn){
            if(findKey(black_piece,files + to_string(rank)) != "null") break;
        }else{
            if(findKey(white_piece,files + to_string(rank)) != "null") break;
        }
        files++;
    }

    rank = row;
    files = col;

    // left direction
    while(files >= 'A'){
        if(files != col) { // skip current position                            // FIX 2: was rank != row
            ans.push_back(files + to_string(rank));
            if(curr_piece != "null") clear_piece(rank,files,curr_piece,move_range);
        }

        if(findKey(search_mp,char(files-1) + to_string(rank)) != "null") break;

        if(white_turn){
            if(findKey(black_piece,files + to_string(rank)) != "null") break;
        }else{
            if(findKey(white_piece,files + to_string(rank)) != "null") break;
        }
        files--;
    }

    sort(ans.begin(),ans.end());
    return ans;
}
private:
  vector<string> bisap_valid_move(string &curr_loc, bool white_turn,string curr_piece = "null"){
    vector<string> ans;
    map<string,string>search_mp = white_turn ? white_piece : black_piece;

      char col  =  curr_loc[0];
      int row = curr_loc[1]-'0'; // converting to integer

    // right up diagonal
    int rank = row;
    char files = col;
    vector<vector<vector<string>>> move_range; 

    if(curr_piece != "null")
      move_range = white_turn ? white_all_piece_range : black_all_piece_range;

        while(rank <= 8 && files <= 'H'){
          if(rank != row) { // skip current position
            ans.push_back(files + to_string(rank));
            if(curr_piece != "null") clear_piece(rank,files,curr_piece,move_range);
          }

          if(findKey(search_mp,char(files+1) + to_string(rank+1)) != "null") break;


          if(white_turn){
            if(findKey(black_piece,files + to_string(rank)) != "null") break;
          }else{
            if(findKey(black_piece,files + to_string(rank)) != "null") break;
          }
          rank++;
          files++;
        }

    // right down diagonal
    rank = row;
    files = col;

    while(rank >= 1 && files >= 'A'){
      if(rank != row) {
        ans.push_back(files + to_string(rank));
        if(curr_piece != "null") clear_piece(rank,files,curr_piece,move_range);
      }
      if(findKey(search_mp,char(files-1) + to_string(rank-1)) != "null") break;

      if(white_turn){
        if(findKey(black_piece,files + to_string(rank)) != "null") break;
      }else{
        if(findKey(black_piece,files + to_string(rank)) != "null") break;
      }
      rank--;
      files--;
    }


    // left up diagonal
    rank = row;
    files = col;

    while(rank <= 8 && files >= 'A'){
      if(rank != row) {
        ans.push_back(files + to_string(rank));
        if(curr_piece != "null") clear_piece(rank,files,curr_piece,move_range);
      }
      if(findKey(search_mp,char(files-1) + to_string(rank+1)) != "null") break;

      if(white_turn){
        if(findKey(black_piece,files + to_string(rank)) != "null") break;
      }else{
        if(findKey(black_piece,files + to_string(rank)) != "null") break;
      }
      rank++;
      files--;
    }


    // right down diagonal
    rank = row;
    files = col;

    while(rank >= 1 && files <= 'H'){
      if(rank != row) {
        ans.push_back(files + to_string(rank));
        if(curr_piece != "null") clear_piece(rank,files,curr_piece,move_range);
      }
      if(findKey(search_mp,char(files+1) + to_string(rank-1)) != "null") break;

      if(white_turn){
        if(findKey(black_piece,files + to_string(rank)) != "null") break;
      }else{
        if(findKey(black_piece,files + to_string(rank)) != "null") break;
      }
      rank--;
      files++;
    }



    sort(ans.begin(),ans.end());
    return ans;
  }

private:
  vector<string> queen_valid_move(string &curr_loc,bool white_turn,string choose_piece = "null"){
    vector<string>ans,ans2;
    ans = rook_valid_move(curr_loc,white_turn,choose_piece != "null" ? choose_piece: "null"), ans2 = bisap_valid_move(curr_loc,white_turn,choose_piece != "null" ? choose_piece : "null");
    ans.insert(ans.end(),ans2.begin(),ans2.end());
    sort(ans.begin(),ans.end());
    return ans;
  }

private: 
  bool is_eligiable_loc(int rank,char files,bool white_turn){
    string next_loc = files+to_string(rank);
    if(white_turn){
      if(findKey(white_piece,next_loc) == "null") return true;
    }else{
      if(findKey(black_piece,next_loc) == "null") return true;
    }
    return false;
  }


  string pawn_contains_n_pawn(string &choose_location){
    for(auto i : n_pawn_piece){
      debug(i);
      if(i.second == choose_location) return i.first;
    }
    return "null";
  }

  int cnt_piece_move_history(vector<pair<string,string>> &move_history,string &last_piece,bool &white_turn){
    int cnt = 0;
    for(int i = 0; i<move_history.size(); i++){
      // if white_turn -> 1 odd if
      // if white_turn -> 0 even if
      if(i+(white_turn)&1 && last_piece == move_history[i].first) cnt++; 
    }
    return cnt;
  }





  string n_pawn_move(vector<pair<string,string>> &move_history , bool &white_turn, string &press_piece_location){ // audesyaa -> n_pawn_ko_location
    debug(press_piece_location);

    if(!white_turn){ // white case
      if(press_piece_location[1] == '5'){ // first condition approved
        pair<string,string> m_back = move_history.back(); // {"P4",D5}
      if(m_back.first[0] == 'P'){ // milo m_back.first[0] = 'P'
        int back_piece_cnt = cnt_piece_move_history(move_history,m_back.first,white_turn); // 1
        debug(back_piece_cnt);
        if(back_piece_cnt == 1 && m_back.second[1] == '5'){ // double move condition 
                                                            // left
          if(press_piece_location[0] - 1 == m_back.second[0]){ // left contion 
            int rank = (press_piece_location[1]-'0') + 1;
            char files = press_piece_location[0] -1;
            n_pawn_piece.push_back({m_back.first,files+to_string(rank)});
            return files + to_string(rank);
          }else if(press_piece_location[0] + 1 == m_back.second[0]){ // right
            int rank = (press_piece_location[1]-'0') + 1;
            char files = press_piece_location[0] +1;
            n_pawn_piece.push_back({m_back.first,files+to_string(rank)});
            return files + to_string(rank);
          }

        }
      }
      }
    }else{ // black case

      if(press_piece_location[1] == '4'){ // first condition approved
        pair<string,string> m_back = move_history.back(); // {"P4",D5}
      if(m_back.first[0] == 'P'){ // milo m_back.first[0] = 'P'
        int back_piece_cnt = cnt_piece_move_history(move_history,m_back.first,white_turn); // 1
        debug(back_piece_cnt);
        if(back_piece_cnt == 1 && m_back.second[1] == '4'){ // double move condition 
                                                            // left
          if(press_piece_location[0] - 1 == m_back.second[0]){ // left contion 
            int rank = (press_piece_location[1]-'0') - 1;
            char files = press_piece_location[0] -1;
            n_pawn_piece.push_back({m_back.first,files+to_string(rank)});
            return files + to_string(rank);
          }else if(press_piece_location[0] + 1 == m_back.second[0]){ // right
            int rank = (press_piece_location[1]-'0') - 1;
            char files = press_piece_location[0] +1;
            n_pawn_piece.push_back({m_back.first,files+to_string(rank)});
            return files + to_string(rank);
          }

        }
      }
      }
    }
    return "null";
  }

  ;
  string pawn_new_piece_opening(bool white_turn,map<string,string> &mp){
    char choose_piece;
    cout << "Choose Piece Between Rook->'R' Queen->'Q' Bisap->'B' Knight->'N' ";
    cin >> choose_piece;
    int cnt = search_number_of_piece(white_turn,mp,choose_piece) + 1;
    string new_piece = choose_piece + to_string(cnt);
    return new_piece;
  }

  vector<string> pawn_valid_move(string &curr_loc,bool white_turn,vector<pair<string,string>> &move_history,string curr_p = "null"){
    // single move
    vector<string> ans;
    char col  =  curr_loc[0];
    int row = curr_loc[1]-'0'; // converting to integer
    bool alter_turn = !white_turn;

    vector<vector<vector<string>>> move_range; 

    if(curr_p != "null")
      move_range = white_turn ? white_all_piece_range : black_all_piece_range;


    if(white_turn){

      // left capture
      int rank = row+1;
      char files = col-1;
      if( is_valid_move(rank,files) && is_eligiable_loc(rank,files,white_turn) && findKey(black_piece,files+to_string(rank)) != "null"){
        ans.push_back(files+to_string(rank));
        if(curr_p != "null") clear_piece(rank, files, curr_p, move_range);
      }

      // single move check
      rank = row+1;                    
      files = col;
      if( is_eligiable_loc(rank,files,white_turn) && is_valid_move(rank,files)
          && findKey(white_piece,files+to_string(rank)) == "null" 
          && findKey(black_piece,files+to_string(rank)) == "null"){
        ans.push_back(files+to_string(rank));
        if(curr_p != "null") clear_piece(rank, files, curr_p, move_range);
      }


      string n_pawn = n_pawn_move(move_history,alter_turn,curr_loc);
      if( n_pawn !="null") ans.push_back(n_pawn);

      // right capture move check
      rank = row+1;
      files = col+1;
      if( is_valid_move(rank,files) && is_eligiable_loc(rank,files,white_turn) && findKey(black_piece,files+to_string(rank)) != "null") {
        ans.push_back(files+to_string(rank));
        if(curr_p != "null") clear_piece(rank, files, curr_p, move_range);
      }




      // double move check
      rank = row+2;
      files = col;
      string curr_piece = findKey(white_piece,col+to_string(row));

      if( is_valid_move(rank,files) && is_eligiable_loc(rank,files,white_turn) 
          && findKey(black_piece,files+to_string(rank)) == "null" 
          && findKey(black_piece,files+to_string(rank-1)) == "null"
          && rank-2 == 2
          && findKey(white_piece,files+to_string(rank)) == "null" 
          && findKey(white_piece,files+to_string(rank-1)) == "null" 
        ){
        ans.push_back(files+to_string(rank));

        if(curr_p != "null") clear_piece(rank, files, curr_p, move_range);
      } 
    }else{


      // left capture move check
      int rank = row-1;
      char files = col-1;
      if( is_valid_move(rank,files) && is_eligiable_loc(rank,files,!white_turn) && findKey(white_piece,files+to_string(rank)) != "null") ans.push_back(files+to_string(rank));

      // n patient case
      string n_pawn = n_pawn_move(move_history,alter_turn,curr_loc);
      if( n_pawn !="null") ans.push_back(n_pawn);

      // single move
      rank = row-1;
      files = col;
      if( is_valid_move(rank,files) && is_eligiable_loc(rank,files,!white_turn) 
          && findKey(black_piece,files+to_string(rank)) == "null" 
          && findKey(white_piece,files+to_string(rank)) == "null"){
        ans.push_back(files+to_string(rank));
        if(curr_p != "null") clear_piece(rank, files, curr_p, move_range);
      }


      // right capture move check
      rank = row-1;
      files = col+1;
      if( is_valid_move(rank,files) && is_eligiable_loc(rank,files,!white_turn) && findKey(white_piece,files+to_string(rank)) != "null"){
        ans.push_back(files+to_string(rank));
        if(curr_p != "null") clear_piece(rank, files, curr_p, move_range);
      }

      // double move check
      rank = row-2;
      files = col;
      string curr_piece = findKey(black_piece,col+to_string(row));

      if( is_valid_move(rank,files) && is_eligiable_loc(rank,files,white_turn) 
          && findKey(black_piece,files+to_string(rank)) == "null" 
          && findKey(black_piece,files+to_string(rank+1)) == "null"
          && rank+2 == 7
          && findKey(white_piece,files+to_string(rank)) == "null" 
          && findKey(white_piece,files+to_string(rank+1)) == "null" 
        )
      {
        ans.push_back(files+to_string(rank));
        if(curr_p != "null") clear_piece(rank, files, curr_p, move_range);
      } 
    }

    sort(ans.begin(),ans.end());


    return ans;
  }


  bool search_all_piece(vector<string> &search_loc,bool white_turn){
    map<string,string> search_des = white_turn ? white_piece : black_piece;
    vector<string> all_piece_move;

    // search in pawn
    for(int i = 1; i<=8; i++){
      vector<string>temp = pawn_valid_move(search_des["P" + to_string(i)], !white_turn, move_history);
      all_piece_move.insert(all_piece_move.end(), temp.begin(), temp.end());
    }

    // search in knight
    return true;
  }

  bool is_valid_king_side_castle(bool white_turn){
    vector<string> search_loc;
    bool ans = false;
    if(white_turn && white_rook2_move){
      search_loc.push_back("E1");
      search_loc.push_back("F1");
      search_loc.push_back("G1");
      ans = search_all_piece(search_loc,white_turn);

    }else if(!white_turn && black_rook2_move){
      search_loc.push_back("E8");
      search_loc.push_back("F8");
      search_loc.push_back("G8");
      ans = search_all_piece(search_loc,white_turn);
    }

    return ans;
  }

  bool is_valid_queen_side_castle(bool white_turn){
    vector<string> search_loc;
    bool ans = false;
    if(white_turn && white_rook1_move){
      search_loc.push_back("E1");
      search_loc.push_back("D1");
      search_loc.push_back("C1");
      ans = search_all_piece(search_loc,white_turn);
    }else if(!white_turn  && black_rook1_move){
      search_loc.push_back("E8");
      search_loc.push_back("D8");
      search_loc.push_back("C8");
      ans = search_all_piece(search_loc,white_turn);
    }



    return ans;
  }

  string castle_move(bool r1,bool r2,bool white_turn,int row,char col){
    map<string,string>piece = white_turn ? white_piece : black_piece;
    if(r1){ // king side
      debug(r2);
      int rank = row;
      char files = col+1;
      while(files != 'H'){
        if(findKey(piece,files + to_string(rank)) != "null") break;
        files++;
      }
      if(files == 'H'){ // left castle possible
        return ('G'+to_string(rank));
      }
    }
    if(r2){ // queen side
      debug(r2);
      int rank = row;
      char files = col-1;
      debug(files);
      while(files != 'A'){
        if(findKey(piece,files + to_string(rank)) != "null") break;
        files--;
      }
      debug(files);
      if(files == 'A'){ // left castle possible
        return ('C'+to_string(rank));
      }
    }
    return "null";
  }




  vector<string> king_valid_move(string &curr_loc,bool white_turn,string curr_piece = "null"){
    vector<string> ans;
      map<string,string>search_mp = white_turn ? white_piece : black_piece;
      char col  =  curr_loc[0];
      int row = curr_loc[1]-'0'; // converting to integer



    vector<vector<vector<string>>> move_range; 

    if(curr_piece != "null")
      move_range = white_turn ? white_all_piece_range : black_all_piece_range;



    // up move
    int rank = row;
    char files = col;
    rank++;
    if( is_valid_move(rank,files) && is_eligiable_loc(rank,files,white_turn)) {
      ans.push_back(files+to_string(rank));
    }


    // down move
    rank = row;
    files = col;
    rank--;
    if( is_valid_move(rank,files) && is_eligiable_loc(rank,files,white_turn)){
      ans.push_back(files+to_string(rank));
    }


    // left move
    rank = row;
    files = col;
    files--;
    if( is_valid_move(rank,files) && is_eligiable_loc(rank,files,white_turn)){
      ans.push_back(files+to_string(rank));
    }

    // right move
    rank = row;
    files = col;
    files++;
    if( is_valid_move(rank,files) && is_eligiable_loc(rank,files,white_turn)){
      ans.push_back(files+to_string(rank));
    }


    // up left diagonal
    rank = row;
    files = col;
    files--;
    rank++;
    if( is_valid_move(rank,files) && is_eligiable_loc(rank,files,white_turn)){
      ans.push_back(files+to_string(rank));
    }



    // up right diagonal
    rank = row;
    files = col;
    files++;
    rank++;
    if( is_valid_move(rank,files) && is_eligiable_loc(rank,files,white_turn)){
      ans.push_back(files+to_string(rank));
    }

    // down left diagonal
    rank = row;
    files = col;
    files--;
    rank--;
    if( is_valid_move(rank,files) && is_eligiable_loc(rank,files,white_turn)){
      ans.push_back(files+to_string(rank));
    }

    // down right diagonal
    rank = row;
    files = col;
    files++;
    rank--;
    if( is_valid_move(rank,files) && is_eligiable_loc(rank,files,white_turn)){
      ans.push_back(files+to_string(rank));
    }


    // check for castle move
    string castle_loc = "";
    if(white_turn){
      castle_loc = castle_move(white_rook1_move, white_rook2_move, white_turn,row ,col);
      if(castle_loc != "null"){
        if(white_rook2_move && is_valid_king_side_castle(white_turn)){ // right side casteling
          ans.push_back(castle_loc);
        } else if( white_rook1_move && is_valid_queen_side_castle(white_turn)) { // left side casteling
          ans.push_back(castle_loc);
        }
      }
    } else{
      castle_loc = castle_move(black_rook1_move, black_rook2_move, white_turn,row ,col);
      if(castle_loc != "null"){
        if(black_rook2_move && is_valid_king_side_castle(white_turn)){ // right side casteling
          ans.push_back(castle_loc);
        } else if( black_rook1_move && is_valid_queen_side_castle(white_turn)){ // left side castaling
          ans.push_back(castle_loc);
        }
      } 

    }

    sort(ans.begin(),ans.end());
    return ans;
  }



private:
  vector<string> knight_valid_move(string &curr_loc,bool white_turn,string curr_piece="null"){
    // first move 


    // whose game is this
    map<string,string>search_mp = white_turn ? white_piece : black_piece;

    vector<string> ans;
    vector<vector<vector<string>>> move_range; 

    if(curr_piece != "null") move_range = white_turn ? white_all_piece_range : black_all_piece_range;

      char col  =  curr_loc[0];
    int row = curr_loc[1]-'0'; // converting to integer



    // left up diagonal move
    int rank = int(row) + 2;
    char files = col - 1;
    if(is_valid_move(rank,files) && findKey(search_mp,files+to_string(rank)) == "null") {
      ans.push_back(files + to_string(rank));
      if(curr_piece != "null") clear_piece(rank, files, curr_piece, move_range);
    }



    // right up diagonal move
    rank = int(row) + 2;
    files = col + 1;
    if(is_valid_move(rank,files) && findKey(search_mp,files+to_string(rank)) == "null") {
      ans.push_back(files + to_string(rank));
      if(curr_piece != "null") clear_piece(rank, files, curr_piece, move_range);
    }


    // left down diagonal move
    rank = int(row) - 2;
    files = col - 1;
    if(is_valid_move(rank,files) && findKey(search_mp,files+to_string(rank)) == "null") {
      ans.push_back(files + to_string(rank));
      if(curr_piece != "null") clear_piece(rank, files, curr_piece, move_range);
    }



    // right down diagonal move
    rank = int(row) - 2;
    files = col + 1;
    if(is_valid_move(rank,files) && findKey(search_mp,files+to_string(rank)) == "null") {
      ans.push_back(files + to_string(rank));
      if(curr_piece != "null") clear_piece(rank, files, curr_piece, move_range);
    }


    // left long up diagonal move
    rank = int(row) + 1;
    files = col - 2;
    if(is_valid_move(rank,files) && findKey(search_mp,files+to_string(rank)) == "null") {
      ans.push_back(files + to_string(rank));
      if(curr_piece != "null") clear_piece(rank, files, curr_piece, move_range);
    }

    // right long up diagonal move
    rank = int(row) + 1;
    files = col + 2;
    if(is_valid_move(rank,files) && findKey(search_mp,files+to_string(rank)) == "null") {
      ans.push_back(files + to_string(rank));
      if(curr_piece != "null") clear_piece(rank, files, curr_piece, move_range);
    }



    // left long down diagonal move
    rank = int(row) - 1;
    files = col - 2;
    if(is_valid_move(rank,files) && findKey(search_mp,files+to_string(rank)) == "null") {
      ans.push_back(files + to_string(rank));
      if(curr_piece != "null") clear_piece(rank, files, curr_piece, move_range);
    }



    // right long down diagonal move
    rank = int(row) - 1;
    files = col + 2;
    if(is_valid_move(rank,files) && findKey(search_mp,files+to_string(rank)) == "null") {
      ans.push_back(files + to_string(rank));
      if(curr_piece != "null") clear_piece(rank, files, curr_piece, move_range);
    }

    sort(ans.begin(),ans.end());
    return ans;
  }

public:
  void play(){

    bool black_castle = false;
    bool white_castle = false;

    bool white_turn = true;
    while(1){
      debug(move_history);

      cout << (white_turn ? " ############# *white turn* #############\n": " ############# *black turn* #############\n");
      print_board(white_turn);

      string choose_piece;
      vector<string> ans,tempans;

      cout << "Choose Piece? ";
      cin >> choose_piece; // P1

      // previous location
      string loc = white_turn ? white_piece[choose_piece] : black_piece[choose_piece];

      if(choose_piece[0] == 'N') ans = knight_valid_move(loc,white_turn);
      else if(choose_piece[0] == 'R') ans = rook_valid_move(loc,white_turn);
      else if(choose_piece[0] == 'B') ans = bisap_valid_move(loc,white_turn);
      else if(choose_piece[0] == 'Q') ans = queen_valid_move(loc,white_turn);
      else if(choose_piece[0] == 'K') ans = king_valid_move(loc,white_turn);
      else if(choose_piece[0] == 'P') ans = pawn_valid_move(loc,white_turn,move_history);
      debug("yhaa samm program aai pugo");

      print_board(white_turn,ans);
      debug(ans);
      string choose_location;
      cout << "Choose Location? ";
      cin >> choose_location; // A4

      bool is_valid_moves = false;
      for(auto i : ans){
        if (choose_location == i){
          is_valid_moves = true;
          break;
        }
      }

      if(is_valid_moves){

        // after move setting new location
        if (white_turn){ 
          // clear previous move
          if(choose_piece[0] == 'N') tempans = knight_valid_move(loc,white_turn,choose_piece);
          else if(choose_piece[0] == 'R') tempans = rook_valid_move(loc,white_turn,choose_piece);
          else if(choose_piece[0] == 'B') tempans = bisap_valid_move(loc,white_turn,choose_piece);
          else if(choose_piece[0] == 'Q') tempans = queen_valid_move(loc,white_turn,choose_piece);
          else if(choose_piece[0] == 'K') tempans = king_valid_move(loc,white_turn,choose_piece);
          else if(choose_piece[0] == 'P') tempans = pawn_valid_move(loc,white_turn,move_history,choose_piece);


          vector<vector<vector<string>>> move_range = white_turn ? white_all_piece_range : black_all_piece_range;
          fill_piece_range(ans,  choose_piece,  choose_location, move_range);
          debug_move(move_range);




          // capture rule
          string pic = findKey(black_piece,choose_location);
          if(pic != "null") {
            black_piece[pic] = "X";
          }

          string n_piece_pawn =  pawn_contains_n_pawn(choose_location);
          if(choose_piece[0] == 'P' && n_piece_pawn != "null") black_piece[n_piece_pawn] = "X"; // n patient case

          if(choose_piece[0] == 'P' && choose_location[1] == '8'){ // generating new piece by pawn
            white_piece[choose_piece] = "X";
            string new_piece =  pawn_new_piece_opening(white_turn,white_piece);
            white_piece[new_piece] = choose_location;
          }else if(choose_piece[0] == 'K' ){
            if((choose_location[0] - white_piece[choose_piece][0]) >1){ // king side castle
              white_piece[choose_piece] = "G1";
              white_piece["R2"] = "F1";
            }else if((choose_location[0] - white_piece[choose_piece][0]) < -1){
              white_piece[choose_piece] = "C1";
              white_piece["R1"] = "D1";
            }else{
              white_piece[choose_piece] = choose_location;
            }
            // left rook castle
            white_rook1_move = false;
            white_rook2_move = false;
          }else if((choose_piece == "R1")){
            white_rook1_move = false;
            white_piece[choose_piece] = choose_location;
          }else if(choose_piece == "R2"){
            white_rook2_move = false;
            white_piece[choose_piece] = choose_location;
          }else{
            white_piece[choose_piece] = choose_location;
          }
        } else {

          // capture rule
          string loc = findKey(white_piece,choose_location);
          if(loc != "null") white_piece[loc] = "X";

          string n_piece_pawn =  pawn_contains_n_pawn(choose_location);
          if(choose_piece[0] == 'P' && n_piece_pawn != "null") white_piece[n_piece_pawn] = "X"; // n patient case

          if(choose_piece[0] == 'P' && choose_location[1] == '1'){ // generating new piece by pawn
            black_piece[choose_piece] = "X";
            string new_piece =  pawn_new_piece_opening(white_turn,black_piece);
            black_piece[new_piece] = choose_location;
          }else if(choose_piece[0] == 'K'){
            if((choose_location[0] - black_piece[choose_piece][0]) >1){ // king side castle
              black_piece[choose_piece] = "G8";
              black_piece["R1"] = "F8";
            }else if((choose_location[0] - black_piece[choose_piece][0]) < -1){
              black_piece[choose_piece] = "C8";
              black_piece["R2"] = "D8";
            }else{
              black_piece[choose_piece] = choose_location;
            }
            black_rook1_move = false;
            black_rook2_move = false;
          }else if((choose_piece == "R1")){
            black_rook1_move = false;
            black_piece[choose_piece] = choose_location;
          }else if(choose_piece == "R2"){
            black_rook2_move = false;
            black_piece[choose_piece] = choose_location;
          }else{
            black_piece[choose_piece] = choose_location;
          }
        }
        // storing all moves in location
        move_history.push_back({choose_piece,choose_location});
        // turun alternating
        white_turn = !white_turn;

      }else{
        cout << "Sorry illigal move!" << endl;
      }
    }
  }
};

int main() {
  chess c;
  c.set_default_value();
  c.play();
  return 0;
}
