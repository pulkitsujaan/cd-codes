#include <iostream>
#include <set>
#include <map>
#include <queue>
using namespace std;

int main() {

    int n, m;
    cout<<"Enter number of NFA states: ";
    cin>>n;

    cout<<"Enter number of input symbols: ";
    cin>>m;

    char symbols[m];
    cout<<"Enter input symbols:\n";
    for(int i=0;i<m;i++)
        cin>>symbols[i];

    map<pair<int,char>, set<int>> nfa;

    int transitions;
    cout<<"Enter number of transitions: ";
    cin>>transitions;

    cout<<"Enter transitions (from state, symbol, to state):\n";

    for(int i=0;i<transitions;i++){
        int from,to;
        char sym;
        cin>>from>>sym>>to;
        nfa[{from,sym}].insert(to);
    }

    set<int> start;
    start.insert(0);

    map<set<int>, int> dfaStates;
    queue<set<int>> q;

    int stateCount = 0;

    dfaStates[start] = stateCount++;
    q.push(start);

    cout<<"\nDFA Transitions:\n";

    while(!q.empty()){

        set<int> current = q.front();
        q.pop();

        for(int i=0;i<m;i++){

            set<int> next;

            for(int s: current){

                if(nfa.count({s,symbols[i]}))
                    next.insert(nfa[{s,symbols[i]}].begin(), nfa[{s,symbols[i]}].end());
            }

            if(next.empty())
                continue;

            if(!dfaStates.count(next)){

                dfaStates[next] = stateCount++;
                q.push(next);
            }

            cout<<"D"<<dfaStates[current]<<" --"<<symbols[i]<<"--> D"<<dfaStates[next]<<endl;
        }
    }

    return 0;
}