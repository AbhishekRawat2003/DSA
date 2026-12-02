#include<iostream>
#include<vector>
using namespace std;

vector<int> breakingRecords(vector<int> scores) {
    int max=scores[0];
    int min=scores[0];
    int minSum=0;
    int maxSum=0;
    for(int i=1;i<scores.size();i++){
        if(scores[i]>max){
            max=scores[i];
            maxSum++;
        }
        if(scores[i]<min){
            min=scores[i];
            minSum++;
        }
    }

    return {maxSum,minSum};
}
int main(){
    vector<int> scores={10,5,20,20,4,5,2,25,1};
    vector<int> result = breakingRecords(scores);
    for(auto num: result){
        cout<< num;
    }
    return 0;
}