#include <iostream>
#include <string>
#include <vector>
#include <algorithm> // to use sort()
using namespace std;

const int NUM_VALUES = 5;

// Input NUM_VALUES of TheType into the vector parameter
template<typename TheType> void Read(vector<TheType>& list) {
   for (int j = 0; j < NUM_VALUES; ++j) {
      cin >> list.at(j);
   }
}

// Output the elements of the vector parameter
template<typename TheType> void Write(const vector<TheType>& list) {
   long unsigned int j;
   for (j = 0; j < list.size(); ++j) {
      cout << list.at(j) << " ";
   }
}

// Return the min, median, and max of the vector parameter in a new vector
template<typename TheType> vector<TheType> GetStatistics(const vector<TheType>& list) {
    int medianIndex = (list.size() - 1) / 2;
    vector<TheType> statistics;
    statistics.push_back(list.front());
    statistics.push_back(list.at(medianIndex));
    statistics.push_back(list.back());
    return statistics;
}

// Read values into a vector, sort the vector, output the sorted vector,
// then output the min, median, and max of the sorted vector
template<typename TheType> void Run(vector<TheType>& list) {
    Read(list);
    sort(list.begin(), list.end());
    Write(list);
    cout << '\n';
    vector<TheType> statistics(GetStatistics(list));
    Write(statistics);
    cout << '\n'; 
}

int main() {
   vector<int> integers(NUM_VALUES);
   Run(integers);
   cout << '\n';

   vector<double> doubles(NUM_VALUES);
   Run(doubles);
   cout << '\n';

   vector<string> strings(NUM_VALUES);
   Run(strings);
   cout << endl;

   return 0;
}