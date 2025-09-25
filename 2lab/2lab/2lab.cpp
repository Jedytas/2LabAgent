#include <iostream>
#include <vector>
#include <set>
#include <string>
#include <random>
#include <algorithm>
#include <iterator>
#include <chrono>
#include <sstream>
#include <numeric>
#include <clocale>

using namespace std;

string generate_uuid(mt19937& gen) {
	static int counter = 0;
	return "id" + to_string(++counter);
}

struct Agent {
	int id;
	set<string> target;
	int count;
	set<string> patents;
	int communications = 0;
	int iters = 0;
};

int randint(int a, int b, mt19937& gen) {
	uniform_int_distribution<> dis(a, b);
	return dis(gen);
}

pair<set<string>, int> generate_target(int a, int b, mt19937& gen) {
	int k = randint(a, b, gen);
	set<string> s;
	for (int i = 0; i < k; ++i) {
		s.insert(generate_uuid(gen));
	}
	return make_pair(s, k);
}

int main() {
	setlocale(LC_ALL, "Russian");
	int n = 4;
	int a = 3, b = 5;

	random_device rd;
	mt19937 gen(rd());

	vector<Agent> agents;
	for (int i = 0; i < n; ++i) {
		auto tgt_pair = generate_target(a, b, gen);
		set<string> tgt = tgt_pair.first;
		int cnt = tgt_pair.second;
		Agent ag;
		ag.id = i;
		ag.target = tgt;
		ag.count = cnt;
		agents.push_back(ag);
	}

	set<string> all;
	for (auto& ag : agents) {
		all.insert(ag.target.begin(), ag.target.end());
	}

	vector<string> all_list(all.begin(), all.end());
	int m = (int)all_list.size() / n;
	int c = (int)all_list.size() % n;

	for (int i = 0; i < n; ++i) {
		int extra = (i == n - 1 ? c : 0);
		for (int j = i * m; j < i * m + m + extra; ++j) {
			agents[i].patents.insert(all_list[j]);
		}
		vector<string> to_remove;
		for (auto& x : agents[i].target) {
			if (agents[i].patents.count(x)) {
				to_remove.push_back(x);
			}
		}
		for (auto& x : to_remove) {
			agents[i].target.erase(x);
			agents[i].patents.erase(x);
		}

		cout << "Agent " << agents[i].id << "\n";
		cout << "Target:\n";
		for (auto& x : agents[i].target) cout << x << "\n";
		cout << "Patents:\n";
		for (auto& x : agents[i].patents) cout << x << "\n";
		cout << "\n";
	}

	vector<int> stack(n);
	iota(stack.begin(), stack.end(), 0);

	int i = 0;
	int swaps = 0;

	while (!stack.empty()) {
		Agent& tek = agents[stack[i]];
		if (tek.target.empty()) {
			stack.erase(stack.begin() + i);
			continue;
		}
		tek.iters++;
		for (int j = 0; j < n && !tek.target.empty(); ++j) {
			if (tek.id == agents[j].id) continue;
			tek.communications++;
			agents[j].communications++;

			vector<string> inter1;
			for (auto& x : tek.target) {
				if (agents[j].patents.count(x)) inter1.push_back(x);
			}

			if (!inter1.empty()) {
				string t1 = inter1.front();
				if (agents[j].target.empty()) {
					swaps++;
					tek.target.erase(t1);
					agents[j].patents.erase(t1);
				}
				else {
					vector<string> inter2;
					for (auto& x : agents[j].target) {
						if (tek.patents.count(x)) inter2.push_back(x);
					}
					if (!inter2.empty()) {
						string t2 = inter2.front();
						swaps++;
						tek.target.erase(t1);
						tek.patents.erase(t2);
						agents[j].target.erase(t2);
						agents[j].patents.erase(t1);
					}
				}
				if (tek.target.empty()) {
					stack.erase(stack.begin() + i);
					i--;
					break;
				}
			}
		}
		i++;
		if (i == (int)stack.size()) {
			if (!swaps) break;
			i = 0;
			swaps = 0;
		}
	}

	if (!stack.empty()) {
		cout << "Не все смогли собрать нужные патенты\n\n";
	}

	for (auto& ag : agents) {
		cout << "Agent " << ag.id
			<< ", Target size: " << ag.count << "\n";
		cout << "Iters: " << ag.iters
			<< ", Communication: " << ag.communications << "\n\n";
	}

	return 0;
}
