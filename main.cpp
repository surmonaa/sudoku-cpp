#include <iostream>
using namespace std;

    // Function declarations
void display_board(int (&board)[9][9]);
void make_move(int (&board)[9][9], int &mistake);
bool check_move(int (&board)[9][9], int row, int column, int number);
void get_move_inputs(int &row, int &column, int &number);
bool check_win(int (&board)[9][9]);
bool check_lose(int mistake);
    // print the soduko to the console


void display_board(int (&board)[9][9]){
    for(int i=0; i<9; i++){
        if(i != 0 && i % 3 == 0){
            cout<<"----------------------------"<<endl;
        }
        for(int j=0; j<9; j++){
            if(j != 0 && j % 3 == 0){
                cout<<"|";
            }
            cout<<" "<<board[i][j]<<" ";
        }
            cout<<endl;
    }
}

bool check_win(int (&board)[9][9]){
    for(int i=0; i<9; i++){
        for(int j=0; j<9; j++){
            if(board[i][j] == 0){
                return false;
            }
        }
    }
    return true;
}

bool check_lose(int mistake){
    if(mistake >= 3){
        cout<<"you lost!"<<endl;
        return true;
    }
    return false;
}  

void get_move_inputs(int &row, int &column, int &number){
    cout<<"Enter a row: ";
    while(row == 0){
        cin>>row;
        if(row < 1 || row > 9){
            cout<<"enter valid number from 1 to 9: ";
            row = 0;
        }
    }
    cout<<"Enter a column: ";
        while(column == 0){
        cin>>column;
        if(column < 1 || column > 9){
            cout<<"enter valid number from 1 to 9: ";
            column = 0;
        }
    }
    cout<<"enter a number: "; 
        while(number == 0){
        cin>>number;
        if(number < 1 || number > 9){
            cout<<"enter valid number from 1 to 9: ";
            number = 0;
        }
    }
}

void make_move(int (&board)[9][9], int &mistake){
    int row = 0, column = 0, number = 0;

    get_move_inputs(row, column, number);

        while(board[row-1][column-1] != 0){
            cout<<"cell is ocuppied"<<endl;

             row = 0, column = 0, number = 0;
        
            get_move_inputs(row, column, number);
        }
        bool valid = check_move(board, row, column, number);
        if(valid == false){
            mistake += 1;
        }
        while(valid == false){
            cout<<"enter another number: ";
            number = 0;
            while(number == 0){
                cin>>number;
                if(number < 1 || number > 9){   
                    cout<<"enter valid number from 1 to 9: ";
                    number = 0; 
                }
            }

            valid = check_move(board, row, column, number);
            if(valid == false){
                mistake += 1;
            }
        }

    display_board(board);
}

bool check_move(int (&board)[9][9], int row, int column, int number){
    row -= 1;
    column -= 1;
    bool valid = true;
    for(int i=0; i<9; i++){
        if(board[row][i] == number || board[i][column] == number){
            cout<<"wrong move"<<endl;
            valid = false;
        }
    }
    
    //3x3 check
    int box_start_row = (row / 3) * 3;
    int box_start_column = (column / 3) * 3;
    
    if(valid == true){
        for(int i=0; i<3; i++){
            for(int j=0; j<3; j++){
                int actual_row = i + box_start_row;
                int actual_column = j + box_start_column;
                if(board[actual_row][actual_column] == number){
                    cout<<"wrong move"<<endl;
                    valid = false;
                }
            }
        }
    }



    if(valid == true){
        board[row][column] = number;
        return true;
    }
    return false;
}


int main() {

    int mistake = 0;

    //initialize the soduko board
    
    int board[9][9] = {
        {0, 0, 6, 0, 0, 0, 5, 0, 8},
        {1, 0, 2, 3, 8, 0, 0, 0, 4},
        {0, 0, 0, 2, 0, 0, 1, 9, 0},
        {0, 0, 0, 0, 6, 3, 0, 4, 5},
        {0, 6, 3, 4, 0, 5, 8, 7, 0},
        {5, 4, 0, 9, 2, 0, 0, 0, 0},
        {0, 8, 7, 0, 0, 4, 0, 0, 0},
        {2, 0, 0, 0, 9, 8, 4, 0, 7},
        {4, 0, 9, 0, 0, 0, 3, 0, 0},
    };

    display_board(board); 

    while(!check_lose(mistake)){
        if(check_win(board)){
            cout<<"you win!"<<endl;
            break;
        }
        make_move(board, mistake);
    }
    system("pause");
    return 0;
}