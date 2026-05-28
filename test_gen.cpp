#include <iostream>
#include <fstream>
#include <vector>
#include <climits>
#include <random>
#include <algorithm>
#include <string>
using namespace std;

void genA_1(const string& filename, int n){
    ofstream fout(filename);
    if(!fout) return;
    fout<<n<<"\n";
    for(int i=1;i<=n;i++) fout<<i<<"\n";
    fout.close();
    cout<<"A_1 generated\n";
}

void genA_2(const string& filename, int n, int val){
    ofstream fout(filename);
    if(!fout) return;
    fout<<n<<"\n";
    for(int i =0;i<n;i++) fout<<val<<"\n";
    fout.close();
    cout<<"A_2 generated\n";
}

void genA_3(const string&filename, int n, int maxVal){
    ofstream fout(filename);
    if(!fout) return;
    fout<<n<<"\n";
    for(int i=1;i<n;i++) fout<<i<<"\n";
    fout<<maxVal<<"\n";
    fout.close();
    cout<<"A_3 generated\n";
}

void genA_4(const string& filename,int n, int maxVal, int minVal){
    ofstream fout(filename);
    if(!fout) return;
    fout<<n<<"\n";
    for(int i =0;i<n-1;i++) fout<<minVal<<"\n";
    fout<<maxVal<<"\n";
    fout.close();
    cout<<"A_4 generated\n";
}

void genA_5(const string& filename, int n){
    ofstream fout(filename);
    if(!fout) return;
    fout <<n<<"\n";
    vector<int> a;
    for(int i =0;i<30000;i++){
        a.push_back(INT_MIN+ i);
        a.push_back(INT_MAX - i);
    }
    for(int i=0;i<30000;i++) a.push_back(0);
    for(int i=0;i<10000;i++) a.push_back((i%2 ? -1:1)*i*1234567);
    a.resize(n);
    // lúc trước(lúc nộp test case) dùng random seed nên mỗi lần chạy sẽ có kết quả khác nhau, nên giờ cho seed cố định để chạy ra kết quả giống nhau.
    //str::mt19937 rng(std::random_device{}()); thay bằng:
    std::mt19937 rng(25120433);
    std::shuffle(a.begin(), a.end(), rng);
    for(int x :a) fout<<x<<"\n";
    fout.close();
    cout<<"A_5 generated\n";
}

string stringgen(int n, string charset){
    string s;
    for(int i=0;i<n;i++){
        s += charset;
    }
    return s;
}

void genB_1(const string& filename, int n, string charset, int strLen){
    ofstream fout(filename);
    if(!fout) return;
    fout<<n<<"\n";
    for(int i=0;i<n;i++) fout<<stringgen(strLen/2, charset)<<"\n";
    fout.close();
    cout<<"B_1 generated\n";
}

void genB_2(const string& filename, int n){
    ofstream fout(filename);
    if(!fout) return;
    fout<<n<<"\n";
    for(int i=0;i<n;i++){
        string s(96,'a');
        int temp = i;
        char c3 = 'a' + (temp%26); temp/=26;
        char c2= 'a' +(temp%26); temp/=26;
        char c1 = 'a' + temp%26;
        s +=c1; s+=c2;s+=c3;
        fout<<s<<"\n";
    }
    fout.close();
    cout<<"B_2 generated\n";
}

void genB_3(const string&filename, int n,  string charset, int strLen, int len){
    ofstream fout(filename);
    if(!fout) return;
    fout<<n<<"\n";
    for(int i=0;i<len;i++){
        fout<<stringgen(strLen, charset)<<"\n";
    }
    for(int i=0;i<n-len;i++){
        string s(strLen-1,'a');
        int temp = i;
        char c = 'b' + (temp%25); temp/=25;
        s += c;
        fout<<s<<"\n";
    }
    fout.close();
    cout<<"B_3 generated\n";
}

void genB_4(const string& filename, int n){
    ofstream fout(filename);
    if(!fout) return;
    fout<<n<<"\n";
    for(int i=0;i<n;i++){
        string s(99,'a');
        int temp = i;
        char c = 'a' + (temp%26); temp/=26;
        s +=c;
        fout<<s<<"\n";
    }
    fout.close();
    cout<<"B_4 generated\n";
}

void genB_5(const string& filename, int n){
    ofstream fout(filename);
    if(!fout) return;
    fout<<n<<"\n";
    vector<string> v;
    string s(98,'a');
    for(int i=0;i<30000;i++) v.push_back(s + char('a'+i%26) + char('a' +(i/26)%26));
    for(int i=0;i<30000;i++) v.push_back(s +char('z' - i%26) + char('z' - (i/26)%26));
    for(int i=0;i<30000;i++) v.push_back(string(100,'a'));
    mt19937 rng(42);
    for(int i=0;i<10000;i++){
        string s(98,'a');
        s+=char('a'+rng()%26);
        s+=char('a'+rng()%26);
        v.push_back(s);
    }
    shuffle(v.begin(),v.end(),rng);
    for(auto &s:v) fout<<s<<"\n";
    fout.close();
    cout<<"B_5 generated\n";
}

void genC_1(const string& filename, int n){
    ofstream fout(filename);
    if(!fout) return;
    fout<<n<<"\n";
    for(int i=0;i<n;i++){
        int len= 10 + (i%91);
        fout<<string(len,'a') <<"\n";
    }
    fout.close();
    cout<<"C_1 generated\n";
}

void genC_2(const string& filename, int n){
    ofstream fout(filename);
    if(!fout) return;
    fout<<n<<"\n";
    for(int i=0;i<n;i++){
        string s(99,'a');
        int temp = i;
        char c = 'a' + (temp%26); temp/=26;
        s +=c;
        fout<<s<<"\n";
    }
    fout.close();
    cout<<"C_2 generated\n";
}

void genC_3(const string& filename, int n){
    ofstream fout(filename);
    if(!fout) return;
    fout<<n<<"\n";
    for(int i=0;i<82;i++){
        int len = 91 - (i%82);
        fout<<string(len,'a') <<"\n";
    }
    for(int i=0;i<n - 82;i++){
        int len = 100 - (i%91);
        fout<<string(len,'a') <<"\n";
    }
    fout.close();
    cout<<"C_3 generated\n";
}

void genC_4(const string& filename, int n, string charset, int strLen, int len){
    ofstream fout(filename);
    if(!fout) return;
    fout<<n<<"\n";
    for(int i=0;i<len;i++){
        fout<<stringgen(strLen, charset)<<"\n";
    }
    for(int i=0;i<n-len;i++){
        string s(strLen-1,'a');
        int temp = i;
        char c = 'a' + (temp%26) ; temp/=26;
        s += c;
        fout<<s<<"\n";
    }
    fout.close();
    cout<<"C_4 generated\n";
}

void genC_5(const string& filename, int n){
    ofstream fout(filename);
    if(!fout) return;
    fout<<n<<"\n";
    vector<string> v;
    mt19937 rng(42);
    for(int i=0;i<3000;i++) v.push_back(string(10+i%91,'a'));
    string pref(99,'a');
    for(int i=0;i<3000;i++) v.push_back(pref + char('a'+i%26));
    for(int i =0;i<3000;i++) v.push_back(string(60,'a'));
    for(int i =0;i<1000;i++){
        int len = 10 +rng()%91;
        string s(len,'a');
        s[len-1] = 'a' + rng()%26;
        v.push_back(s);
    }
    shuffle(v.begin(),v.end(),rng);
    for(auto &s:v) fout<< s<<'\n';
    fout.close();
    cout<<"C_5 generated\n";
}

int main(int argc, char* argv[]){
    if(argc!= 3){
        cerr << "Usage: "<< argv[0]<< " <int/strlexi/strlenlexi> <1/2/3/4/5>\n";
        return 1;
    }
    string problem = argv[1];
    int id = stoi(argv[2]);
    if (id< 1||id> 5) {
        cerr<< "Test id must be from 1 to 5\n";
        return 1;
    }
    const int NA = 100000, NB = 100000, NC = 10000;
    const int maxLen = 100;
    const string charset2 = "fF";
    const string charset3 = "a";
    const string charset4 = "a";
    string filename ="test00" + to_string(id)+".in";
    if(problem == "int"){
        switch(id){
            case 1:
                genA_1(filename, NA);
                break;
            case 2:
                genA_2(filename, NA, INT_MAX);
                break;
            case 3:
                genA_3(filename, NA, INT_MAX);
                break;
            case 4:
                genA_4(filename, NA, INT_MAX, INT_MIN);
                break;
            case 5:
                genA_5(filename, NA);
                break;
        }
    }
    else if(problem == "strlexi"){
        switch(id){
            case 1:
                genB_1(filename, NB, charset2, maxLen);
                break;
            case 2:
                genB_2(filename, NB);
                break;
            case 3:
                genB_3(filename, NB, charset3, maxLen, 95000);
                break;
            case 4:
                genB_4(filename, NB);
                break;
            case 5:
                genB_5(filename, NB);
                break;
        }
    }
    else if(problem == "strlenlexi"){
        switch(id){
            case 1:
                genC_1(filename, NC);
                break;
            case 2:
                genC_2(filename, NC);
                break;
            case 3:
                genC_3(filename, NC);
                break;
            case 4:
                genC_4(filename, NC, charset4, maxLen / 2, 8000);
                break;
            case 5:
                genC_5(filename, NC);
                break;
        }
    }
    else{
        cerr << "Invalid problem type.\n";
        cerr << "Use: int | strlexi | strlenlexi\n";
        return 1;
    }
    return 0;
}