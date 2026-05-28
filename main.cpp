#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

/**
* Part 1 - N Queens
*
* Each vector<string> should represent a chess board where each string is
* a row containing '.' or 'Q' as characters. This function should return
* ALL solutions, not just any valid solution.
*/
vector<vector<string>> solveNQueens(int n) {
  vector<vector<string>> results;
  // nxn board, each line starting as '... (...)'
  vector<string> board(n, string(n, '.'));
  
  // diag1 = top left -> bot right; row - col captures behavior (row+1 = col-1)
  // diag2 = bot left -> top right; row + col captures behavior (row+1 = col+1) 
  vector<bool> cols(n, false);
  vector<bool> diag1(2 * n - 1, false); // max of 1 dimension = n-1, shift by +(n-1) to avoid negative
  vector<bool> diag2(2 * n - 1, false); // range 0 -> 2*(n-1) = 2n - 2, num elements thus 2n - 2 + 1 = 2n - 1
  
  auto backtrack = [& /* capture all */](auto& self, int row) -> void {
    // end case, all rows complete
    if (row == n) {
      results.push_back(board);
      return;
    }
    // all cols
    for (int col = 0; col < n; col++) {
      // check collision b4 place
      if (cols[col] || diag1[row - col + (n - 1)] || diag2[row + col])
          continue;
      
      // place queen
      board[row][col] = 'Q';
      cols[col] = true;
      diag1[row - col + (n - 1)] = true;
      diag2[row + col] = true;
      
      self(self, row + 1); // attempt next
      
      // next rows all tried, try next col of this row
      board[row][col] = '.';
      cols[col] = false;
      diag1[row - col + (n - 1)] = false;
      diag2[row + col] = false;
    }
  };
  
  backtrack(backtrack, 0);
  return results;
}

/**
* Part 2 - Possible Recipes
*/
vector<string> findAllRecipes(vector<string>& recipes, vector<vector<string>>& ingredients, vector<string>& supplies) {
  unordered_map<string, vector<string>> graph; // ing -> [recipes needed in]
  unordered_map<string, int> indegree;         // recipe -> num ing needed

  // make graph
  for (int i = 0; i < recipes.size(); i++) {
    // num ing needed
    indegree[recipes[i]] = ingredients[i].size();
    // map recipes to ing
    for (string ing : ingredients[i]) {
      graph[ing].push_back(recipes[i]);
    }
  }

  // queue of had things
  queue<string> q;
  for (string s : supplies) q.push(s);

  vector<string> results;
  // while have things
  while (!q.empty()) {
    // get ing
    string curr = q.front();
    q.pop();
    // for each recip req in
    for (string recipe : graph[curr]) {
      indegree[recipe]--;
      // if recipe can be made, add to had things & res
      if (indegree[recipe] == 0) {
        results.push_back(recipe);
        q.push(recipe);
      }
    }
  }
  return results;
}

/**
* Part 3 - Cheapest Flight
*/
int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
  // adj list, from -> [(to, cost)]
  vector<vector<pair<int,int>>> adj(n);
  for (vector<int> flight : flights) {
    adj[flight[0]].push_back({flight[1], flight[2]});
  }

  // pq (cost, to, num stops to get to), sort by cost
  priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<>> pq;
  
  // separate costs by stop amnt
  vector<vector<int>> costStops(n, vector<int>(k+2, INT_MAX)); // 0 -> stops + start & end node

  pq.push({0, src, 0});
  costStops[src][0] = 0;

  while (!pq.empty()) {
    // get curr shortest
    auto [cost, stop, numStops] = pq.top(); 
    pq.pop();

    if (stop == dst) return cost; // reached dest
    if (numStops > k) continue; // too many stops

    for (auto [next, nextCost] : adj[stop]) {
      int candidate = cost + nextCost;
      if (candidate < costStops[next][numStops + 1]) { // better for that num of stops
        costStops[next][numStops + 1] = candidate;
        pq.push({candidate, next, numStops + 1});
      }
    }
  }
  // no path
  return -1;
}

int main() {
  cout << boolalpha;

  auto parseNQSolution = [](vector<vector<string>> sol, int expectedSize, string expected="") -> bool {
    string parsedSol = "";
    parsedSol += "[";
    for (int i = 0; i < sol.size(); i++) {
      parsedSol += "[";
      vector<string> board = sol[i];
      for (int j = 0; j < board.size(); j++) {
        string row = board[j];
        parsedSol += "\"" + row + "\"";
        if (j + 1 != board.size()) parsedSol += ",";
      }
      parsedSol += "]";
      if (i + 1 != sol.size()) parsedSol += ",";
    }
    parsedSol += "]";

    cout << parsedSol << endl;

    return (expected != "") ? parsedSol == expected : true;
  };
  vector<vector<string>> nq1 = solveNQueens(1);
  vector<vector<string>> nq2 = solveNQueens(2);
  vector<vector<string>> nq3 = solveNQueens(3);
  vector<vector<string>> nq4 = solveNQueens(4);
  vector<vector<string>> nq5 = solveNQueens(5);
  vector<vector<string>> nq6 = solveNQueens(10);

  bool nq1y = parseNQSolution(nq1, 1, "[[\"Q\"]]");
  cout << nq1y << endl;
  bool nq2y = parseNQSolution(nq2, 0, "[]");
  cout << nq2y << endl;
  bool nq3y = parseNQSolution(nq3, 0, "[]");
  cout << nq3y << endl;
  bool nq4y = parseNQSolution(nq4, 2, "[[\".Q..\",\"...Q\",\"Q...\",\"..Q.\"],[\"..Q.\",\"Q...\",\"...Q\",\".Q..\"]]");
  cout << nq4y << endl;
  bool nq5y = parseNQSolution(nq5, 10);
  cout << nq5y << endl;
  bool nq6y = parseNQSolution(nq6, 724);
  cout << nq6y << endl;

  
  auto parsePRSolution = [](vector<string> sol, int expectedSize, string expected="") -> bool {
    string parsedSol = "";
    parsedSol += "[";
    for (int i = 0; i < sol.size(); i++) {
      string item = sol[i];
      parsedSol += "\"" + item + "\"";
      if (i + 1 != sol.size()) parsedSol += ",";
    }
    parsedSol += "]";

    cout << parsedSol << endl;

    return (expected != "") ? parsedSol == expected : true;
  };

  // sing
  vector<string> pr1recipes = {"bread"};
  vector<vector<string>> pr1ing = {{"yeast","flour"}};
  vector<string> pr1supplies = {"yeast","flour","corn"};
  vector<string> pr1 = findAllRecipes(pr1recipes, pr1ing, pr1supplies);
  bool pr1y = parsePRSolution(pr1, 1, "[\"bread\"]");
  cout << pr1y << endl;

  // 2 recip, chain
  vector<string> pr2recipes = {"bread","sandwich"};
  vector<vector<string>> pr2ing = {{"yeast","flour"},{"bread","meat"}};
  vector<string> pr2supplies = {"yeast","flour","meat"};
  vector<string> pr2 = findAllRecipes(pr2recipes, pr2ing, pr2supplies);
  bool pr2y = parsePRSolution(pr2, 2, "[\"bread\",\"sandwich\"]");
  cout << pr2y << endl;

  // 3 recip, longer chain
  vector<string> pr3recipes = {"bread","sandwich","burger"};
  vector<vector<string>> pr3ing = {{"yeast","flour"},{"bread","meat"},{"sandwich","meat","bread"}};
  vector<string> pr3supplies = {"yeast","flour","meat"};
  vector<string> pr3 = findAllRecipes(pr3recipes, pr3ing, pr3supplies);
  bool pr3y = parsePRSolution(pr3, 3, "[\"bread\",\"sandwich\",\"burger\"]");
  cout << pr3y << endl;

  // neither
  vector<string> pr4recipes = {"6","7"};
  vector<vector<string>> pr4ing = {{"7"},{"6"}};
  vector<string> pr4supplies = {"x","y"};
  vector<string> pr4 = findAllRecipes(pr4recipes, pr4ing, pr4supplies);
  bool pr4y = parsePRSolution(pr4, 0, "[]");
  cout << pr4y << endl;

  // 1 created, other naw
  vector<string> pr5recipes = {"white powder","cake"};
  vector<vector<string>> pr5ing = {{"flour","sugar"}, {"flour","eggs","sugar"}};
  vector<string> pr5supplies = {"flour","sugar"};
  vector<string> pr5 = findAllRecipes(pr5recipes, pr5ing, pr5supplies);
  bool pr5y = parsePRSolution(pr5, 1, "[\"white powder\"]");
  cout << pr5y << endl;


  // example
  vector<vector<int>> cf1flights = {{0,1,100},{1,2,100},{2,0,100},{1,3,600},{2,3,200}};
  int cf1 = findCheapestPrice(4, cf1flights, 0, 3, 1);
  bool cf1y = (cf1 == 700);
  cout << cf1 << endl << cf1y << endl;

  // too many stops to reach
  vector<vector<int>> cf2flights = {{0,1,100},{1,2,100},{2,3,100}};
  int cf2 = findCheapestPrice(4, cf2flights, 0, 3, 1);
  bool cf2y = (cf2 == -1);
  cout << cf2 << endl << cf2y << endl;

  // cheaper path too many stops - shorter over cheaper
  vector<vector<int>> cf3flights = {{0,1,100},{1,5,100},{5,3,100},{0,2,500},{2,3,1}};
  int cf3 = findCheapestPrice(6, cf3flights, 0, 3, 1);
  bool cf3y = (cf3 == 501);
  cout << cf3 << endl << cf3y << endl;

  // src = dst
  vector<vector<int>> cf4flights = {{0,1,100},{1,2,100}};
  int cf4 = findCheapestPrice(3, cf4flights, 0, 0, 0);
  bool cf4y = (cf4 == 0);
  cout << cf4 << endl << cf4y << endl;

  // cheaper over shorter
  vector<vector<int>> cf5flights = {{0,1,1},{1,2,1},{2,3,1},{0,3,1000}};
  int cf5 = findCheapestPrice(4, cf5flights, 0, 3, 10);
  bool cf5y = (cf5 == 3);
  cout << cf5 << endl << cf5y << endl;

  if (nq1y && nq2y && nq3y && nq4y && nq5y && nq6y) cout << "All NQ tests passed" << endl;
  if (pr1y && pr2y && pr3y && pr4y && pr5y) cout << "All PR tests passed" << endl;
  if (cf1y && cf2y && cf3y && cf4y && cf5y) cout << "All CF tests passed" << endl;

  return 1;
}