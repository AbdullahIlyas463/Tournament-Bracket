#define _CRT_SECURE_NO_WARNINGS
#include "httplib.h"
#include <sstream>
#include <mutex>
#include <memory>
#include <functional>
#include <vector>
#define main tournament_demo_main   // your original main() stays in the file but is never used
#include "tournament.h"             // YOUR original code, unchanged
#undef main
using namespace std;

unique_ptr<Tournament> T(new Tournament());
mutex M;
typedef const httplib::Request& Rq;
typedef httplib::Response& Rs;

string esc(const string& s)
{
	string o;
	for (char c : s) {
		if (c == '"' || c == '\\') { o += '\\'; o += c; }
		else if (c == '\n') o += "\\n";
		else if (c != '\r') o += c;
	}
	return o;
}

// Your class prints with cout, so we capture that text instead of changing the class
string capture(const function<void()>& f)
{
	ostringstream b;
	auto* old = cout.rdbuf(b.rdbuf());
	f();
	cout.rdbuf(old);
	string s = b.str();
	while (!s.empty() && s.back() == '\n') s.pop_back();
	return s;
}

// Rebuilds the tree as JSON from the lines printed by printBracket() (preorder)
string toJson(const vector<string>& L, size_t& i)
{
	if (i >= L.size()) return "null";
	string t = L[i++];
	size_t p = t.find(" [node ");
	string label = t.substr(0, p), rest = t.substr(t.find(']', p) + 1);
	ostringstream o;
	o << "{\"id\":" << atoi(t.c_str() + p + 7);
	if (label == "Empty slot" || (!label.empty() && label.back() == ')'))
	{
		string name; int rating = 0;
		if (label != "Empty slot") { size_t q = label.rfind(" ("); name = label.substr(0, q); rating = atoi(label.c_str() + q + 2); }
		o << ",\"type\":\"team\",\"name\":\"" << esc(name) << "\",\"rating\":" << rating
		  << ",\"bye\":" << (rest.find("(bye)") != string::npos ? "true" : "false") << "}";
	}
	else
	{
		string w = rest.rfind(" -> ", 0) == 0 ? rest.substr(4) : "";
		string l = toJson(L, i), r = toJson(L, i);
		o << ",\"type\":\"match\",\"round\":\"" << esc(label) << "\",\"winner\":\"" << esc(w) << "\",\"left\":" << l << ",\"right\":" << r << "}";
	}
	return o.str();
}

void act(Rs res, const function<void()>& f)
{
	lock_guard<mutex> g(M);
	string m = capture(f);
	res.set_content(string("{\"ok\":") + (m.rfind("ERROR", 0) != 0 ? "true" : "false") + ",\"message\":\"" + esc(m) + "\"}", "application/json");
}

bool okName(const string& s)
{
	if (s.empty() || s.size() > 30) return false;
	for (char c : s) if (!isalnum((unsigned char)c) && c != ' ' && c != '-' && c != '_') return false;
	return true;
}

int main()
{
	httplib::Server svr;
	svr.set_mount_point("/", "./web");

	svr.Get("/api/state", [](Rq, Rs res) {
		lock_guard<mutex> g(M);
		string b = capture([] { T->printBracket(); });
		vector<string> L; istringstream in(b); string ln;
		while (getline(in, ln)) L.push_back(ln.substr(ln.find_first_not_of(' ')));
		size_t i = 0;
		string tree = b.find("[node ") == string::npos ? "null" : toJson(L, i);
		auto part = [](function<void()> f) { return esc(capture(f)); };
		res.set_content("{\"tree\":" + tree + ",\"ready\":\"" + part([] { T->checkReady(); }) + "\",\"measures\":\"" + part([] { T->printMeasures(); })
			+ "\",\"fixtures\":\"" + part([] { T->printFixtures(); }) + "\",\"levels\":\"" + part([] { T->printLevels(); }) + "\"}", "application/json");
	});

	svr.Post("/api/create", [](Rq r, Rs res) { act(res, [&] { T->createFinal(atoi(r.get_param_value("id").c_str())); }); });
	svr.Post("/api/split", [](Rq r, Rs res) {
		act(res, [&] { T->splitMatch(atoi(r.get_param_value("id").c_str()), atoi(r.get_param_value("left").c_str()), atoi(r.get_param_value("right").c_str())); });
	});
	svr.Post("/api/team", [](Rq r, Rs res) {
		string n = r.get_param_value("name");
		if (!okName(n)) { res.set_content("{\"ok\":false,\"message\":\"Team name: letters, digits, spaces, - or _ only (max 30).\"}", "application/json"); return; }
		act(res, [&] { T->assignTeam(atoi(r.get_param_value("id").c_str()), n, atoi(r.get_param_value("rating").c_str())); });
	});
	svr.Post("/api/result", [](Rq r, Rs res) { act(res, [&] { T->recordResult(atoi(r.get_param_value("id").c_str()), r.get_param_value("winner")); }); });
	svr.Post("/api/withdraw", [](Rq r, Rs res) { act(res, [&] { T->withdrawTeam(r.get_param_value("name")); }); });
	svr.Post("/api/journey", [](Rq r, Rs res) { act(res, [&] { T->teamJourney(r.get_param_value("name")); }); });
	svr.Post("/api/meeting", [](Rq r, Rs res) { act(res, [&] { T->firstMeeting(r.get_param_value("a"), r.get_param_value("b")); }); });
	svr.Post("/api/reset", [](Rq, Rs res) { act(res, [&] { T.reset(new Tournament()); cout << "Tournament reset."; }); });

	const char* env = getenv("PORT");
	int port = env ? atoi(env) : 8081;
	cout << "Tournament Bracket running at http://localhost:" << port << "\n(Press Ctrl+C to stop)\n";
	svr.listen(env ? "0.0.0.0" : "127.0.0.1", port);
	return 0;
}
