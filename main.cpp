#include <iostream>
#include <vector>
#include <tuple>
#include <queue>

using namespace std;


//funkcja sprawdza, czy drugi argument pojawia sie w tablicy danej pierwszym argumentem
bool checkDependency(vector <char> &variablesInTask, char variableModified)
{
    for(int k = 0; k < variablesInTask.size(); k++)
    {
        if(variableModified == variablesInTask[k])
        {
            return false;
        }
    }
    return true;
}

//funkcja wypisuje tablice tupli w formacie podanym w tresci zadania
void printTupleVector(char name, vector <tuple<char, char>> container)
{
    cout<<name<<" = { ";
    for(auto x:container)
    {
        cout<<"("<<get<0>(x)<<", "<<get<1>(x)<<"), ";
    }
    cout<<"}"<<endl;
}

//funkcja sprawdza, czy w drzewie da sie osiagnac zadany wierzcholek uzywajac metody DFS
bool treeReachabilityDFS(vector<vector <int>> &graph, int destinationVertice, int currentVertice)
{
    if(currentVertice == destinationVertice)
        return true;
    bool canReach = false;
    for(int i = 0; i < graph[currentVertice].size(); i++)
        if(treeReachabilityDFS(graph, destinationVertice, graph[currentVertice][i]))
            return true;

    return false;
}

void printGraph(vector<vector <int>> &dependencyGraph, string word)
{
    cout<<"digraph g{"<<endl;
    for(int i = 0; i < dependencyGraph.size(); i++)
        for(int j = 0; j < dependencyGraph[i].size(); j++)
            cout<<i<<" -> "<<dependencyGraph[i][j]<<endl;


    for(int i = 0; i < word.length(); i++)
        cout<<i<<"[label="<<word[i]<<"]"<<endl;

    cout<<'}'<<endl;
}

int main()
{
    //przyjmuje, ze beda wykorzystywane tylko male litery alfabetu lacinskiego, na poczatku trzeba podac dlugosc alfabetu
    //format wejsciowy bedzie zahcowany taki jak w zadaniu, zakladam, ze taski beda podawane w kolejnosci alfabetycznej
    int alphabetLength;
    cin>>alphabetLength;
    cin.ignore();
    //variablesInTask dla danego task'a przechowuje, ktore zmienne sa uzywane przez task o indeksie i
    vector<vector <char>> variablesInTask(alphabetLength);
    vector <char> modifiedVariables;
    string line;
    string alphabet;
    //przyjmuje postac wejsciowa slowa jak w zadaniu
    string word;

    for(int i = 0; i < alphabetLength; i++)
    {
        getline(cin, line);
        modifiedVariables.push_back(line[4]);
        for(int j = 5; j < line.length(); j++)
        {
            if(line[j] > 96 && line[j] < 123)
            {
                variablesInTask[i].push_back(line[j]);
            }
        }
    }
    getline(cin, alphabet);
    getline(cin, word);
    word.erase(0, 4);
    int wordLength = word.length();


    //wyznaczenie D oraz I
    vector <tuple<char, char>> D;
    vector <tuple<char, char>> I;

    vector<vector <bool>> graph(alphabetLength, vector <bool>(alphabetLength, 0));

    for(char i = 'a'; i < 97+alphabetLength; i++)
    {
        for(char j = 'a'; j < 97+alphabetLength; j++)
        {
            if(i==j)
            {
                D.push_back(make_tuple(i, j));
                graph[i-97][j-97] = 1;
            }
            else
            {
                //tutaj trzeba sprawdzic, czy w zadaniu j sa  uzywane jakiekolwiek zmienne modyfikowane w zadaniu i
                //a takze czy w zadaniu i sa uzywane jakiekolwiek zmienne modyfikowane w zadaniu j
                if(checkDependency(variablesInTask[j-97], modifiedVariables[i-97]) && checkDependency(variablesInTask[i-97], modifiedVariables[j-97]))
                    I.push_back(make_tuple(i, j));
                else
                {
                    D.push_back(make_tuple(i, j));
                    graph[i-97][j-97] = 1;
                    graph[j-97][i-97] = 1;
                }
            }
        }
    }
    printTupleVector('D', D);
    printTupleVector('I', I);

    //teraz idac od tylu napisu oznaczam wszystkie osiagalne za nim i przed dodaniem nowej krawedzi sprawdzam, czy dany wierzcholek jest osiagalny

    vector<vector <int>> dependencyGraph(wordLength);

    for(int i = wordLength-2; i >= 0; i--)
    {
        for(int j = i+1; j < wordLength; j++)
        {
            //jezeli jest krawedz i jeszcze nie da sie osiagnac j z i, dodajemy do wynikowego grafu te krawedz
            if(graph[word[i]-97][word[j]-97])
            {
                if(!treeReachabilityDFS(dependencyGraph, j, i))
                {
                    dependencyGraph[i].push_back(j);
                }
            }
        }
    }
    printGraph(dependencyGraph, word);

    queue <int> q;
    vector <int> incomingEdgesNumber(wordLength, 0);
    vector <int> latestPossibleVisitTime(wordLength, INT_MAX);
    for(auto x:dependencyGraph)
        for(auto y:x)
            incomingEdgesNumber[y]++;


    for(int i = 0; i < incomingEdgesNumber.size(); i++)
    {
        if(incomingEdgesNumber[i]==0)
        {
            q.push(i);
            latestPossibleVisitTime[i] = 0;
        }
    }
    while(!q.empty())
    {
        int currentVertice = q.front();
        q.pop();
        for(auto x:dependencyGraph[currentVertice])
        {
            latestPossibleVisitTime[x] = latestPossibleVisitTime[currentVertice]+1;
            q.push(x);
        }
    }
    int maxVisitTime = INT_MIN;
    for(auto x:latestPossibleVisitTime)
        if(maxVisitTime<x)
            maxVisitTime = x;

    vector <vector<char>> FNF(maxVisitTime+1);
    for(int i = 0; i < latestPossibleVisitTime.size(); i++)
        FNF[latestPossibleVisitTime[i]].push_back(word[i]);

    cout<<"FNF([w]) = ";

    for(auto x:FNF)
    {
        cout<<"(";
        for(auto y:x)
            cout<<y;
        cout<<")";
    }
    cout<<endl;




    return 0;
}

