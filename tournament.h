#include<iostream>
using namespace std;

class Tournament
{
    class Node
    {
    public:
        int nodeID;
        string teamName;
        int rating;
        string winner;
        int winnerRating;
        Node* left;
        Node* right;

        Node(int id)
        {
            nodeID = id;
            teamName = "";
            rating = 0;
            winner = "";
            winnerRating = 0;
            left = right = nullptr;
        }
    };

    Node* root;

    bool isMatch(Node* n) const
    {
        return n != nullptr && n->left != nullptr && n->right != nullptr;
    }

    bool isTeamSlot(Node* n) const
    {
        return n != nullptr && n->left == nullptr && n->right == nullptr;
    }

    bool isDecided(Node* n) const
    {
        if (n == nullptr)
            return false;
        if (isTeamSlot(n))
            return !n->teamName.empty();
        return !n->winner.empty();
    }

    string competitor(Node* n) const
    {
        if (n == nullptr)
            return "";
        if (isTeamSlot(n))
            return n->teamName;
        return n->winner;
    }

    int competitorRating(Node* n) const
    {
        if (n == nullptr)
            return 0;
        if (isTeamSlot(n))
            return n->rating;
        return n->winnerRating;
    }

    Node* findNode(Node* n, int id) const
    {
        if (n == nullptr)
            return nullptr;
        if (n->nodeID == id)
            return n;

        Node* found = findNode(n->left, id);
        if (found != nullptr)
            return found;
        return findNode(n->right, id);
    }

    Node* findTeam(Node* n, const string& name) const
    {
        if (n == nullptr)
            return nullptr;

        if (isTeamSlot(n) && n->teamName == name)
            return n;

        Node* found = findTeam(n->left, name);
        if (found != nullptr)
            return found;
        return findTeam(n->right, name);
    }

    bool teamNameExists(Node* n, const string& name) const
    {
        return findTeam(n, name) != nullptr;
    }

    bool idExists(Node* n, int id) const
    {
        return findNode(n, id) != nullptr;
    }

    void destroy(Node* n)
    {
        if (n == nullptr)
            return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    int countEmptySlots(Node* n) const
    {
        if (n == nullptr)
            return 0;
        if (isTeamSlot(n))
            return n->teamName.empty() ? 1 : 0;
        return countEmptySlots(n->left) + countEmptySlots(n->right);
    }

    int deepestTeamDepth(Node* n, int depth) const
    {
        if (n == nullptr)
            return depth - 1;
        if (isTeamSlot(n))
            return depth;
        int leftDepth = deepestTeamDepth(n->left, depth + 1);
        int rightDepth = deepestTeamDepth(n->right, depth + 1);
        return leftDepth > rightDepth ? leftDepth : rightDepth;
    }

    int countTeams(Node* n) const
    {
        if (n == nullptr)
            return 0;
        if (isTeamSlot(n))
            return n->teamName.empty() ? 0 : 1;
        return countTeams(n->left) + countTeams(n->right);
    }

    int countMatches(Node* n) const
    {
        if (n == nullptr)
            return 0;
        return (isMatch(n) ? 1 : 0) + countMatches(n->left) + countMatches(n->right);
    }

    int heightMatches(Node* n) const
    {
        if (n == nullptr || isTeamSlot(n))
            return 0;
        int l = heightMatches(n->left);
        int r = heightMatches(n->right);
        return 1 + (l > r ? l : r);
    }

    int countByes(Node* n, int depth, int deepest) const
    {
        if (n == nullptr)
            return 0;
        if (isTeamSlot(n))
            return (!n->teamName.empty() && depth < deepest) ? 1 : 0;
        return countByes(n->left, depth + 1, deepest) +
            countByes(n->right, depth + 1, deepest);
    }

    void predict(Node* n, string& name, int& rating) const
    {
        if (n == nullptr)
        {
            name = "";
            rating = 0;
            return;
        }

        if (isTeamSlot(n))
        {
            name = n->teamName;
            rating = n->rating;
            return;
        }

        string leftName, rightName;
        int leftRating = 0, rightRating = 0;
        predict(n->left, leftName, leftRating);
        predict(n->right, rightName, rightRating);

        if (leftName.empty())
        {
            name = rightName;
            rating = rightRating;
        }
        else if (rightName.empty())
        {
            name = leftName;
            rating = leftRating;
        }
        else if (leftRating >= rightRating)
        {
            name = leftName;
            rating = leftRating;
        }
        else
        {
            name = rightName;
            rating = rightRating;
        }
    }

    string roundName(Node* n) const
    {
        int distanceFromFinal = depthFromRoot(root, n->nodeID, 0);
        if (distanceFromFinal == 0)
            return "Final";
        if (distanceFromFinal == 1)
            return "Semi-final";
        if (distanceFromFinal == 2)
            return "Quarter-final";
        return "Early round";
    }

    int depthFromRoot(Node* n, int id, int depth) const
    {
        if (n == nullptr)
            return -1;
        if (n->nodeID == id)
            return depth;
        int d = depthFromRoot(n->left, id, depth + 1);
        if (d != -1)
            return d;
        return depthFromRoot(n->right, id, depth + 1);
    }

    void printBracket(Node* n, int depth, int deepest) const
    {
        if (n == nullptr)
            return;

        for (int i = 0; i < depth; i++)
            cout << "  ";

        if (isMatch(n))
        {
            cout << roundName(n) << " [node " << n->nodeID << "]";
            if (!n->winner.empty())
                cout << " -> " << n->winner;
            cout << endl;
        }
        else
        {
            if (n->teamName.empty())
                cout << "Empty slot";
            else
                cout << n->teamName << " (" << n->rating << ")";
            cout << " [node " << n->nodeID << "]";
            if (!n->teamName.empty() && depth < deepest)
                cout << " (bye)";
            cout << endl;
        }

        printBracket(n->left, depth + 1, deepest);
        printBracket(n->right, depth + 1, deepest);
    }

    void printAtLevel(Node* n, int current, int target, bool& first) const
    {
        if (n == nullptr)
            return;

        if (current == target)
        {
            if (!first)
                cout << ", ";
            if (isMatch(n))
                cout << "Match " << n->nodeID;
            else if (n->teamName.empty())
                cout << "Empty slot " << n->nodeID;
            else
                cout << n->teamName;
            first = false;
            return;
        }

        printAtLevel(n->left, current + 1, target, first);
        printAtLevel(n->right, current + 1, target, first);
    }

    void printFixturesPostorder(Node* n, bool& first) const
    {
        if (n == nullptr)
            return;
        printFixturesPostorder(n->left, first);
        printFixturesPostorder(n->right, first);
        if (isMatch(n))
        {
            if (!first)
                cout << " -> ";
            cout << "Match " << n->nodeID;
            first = false;
        }
    }

    bool findParent(Node* n, Node* child, Node*& parent) const
    {
        if (n == nullptr)
            return false;
        if (n->left == child || n->right == child)
        {
            parent = n;
            return true;
        }
        return findParent(n->left, child, parent) || findParent(n->right, child, parent);
    }

    int printJourneyUp(Node* current, Node* child, const string& teamName,
        string& eliminatedRound) const
    {
        if (current == nullptr)
            return 0;

        if (current == child)
            return 1;

        int leftResult = printJourneyUp(current->left, child, teamName, eliminatedRound);
        if (leftResult != 0)
        {
            if (leftResult == 2)
                return 2;

            printJourneyStep(current, current->right, teamName);
            if (isMatch(current) && !current->winner.empty() &&
                current->winner != teamName)
            {
                eliminatedRound = roundName(current);
                return 2;
            }
            return 1;
        }

        int rightResult = printJourneyUp(current->right, child, teamName, eliminatedRound);
        if (rightResult != 0)
        {
            if (rightResult == 2)
                return 2;

            printJourneyStep(current, current->left, teamName);
            if (isMatch(current) && !current->winner.empty() &&
                current->winner != teamName)
            {
                eliminatedRound = roundName(current);
                return 2;
            }
            return 1;
        }

        return 0;
    }

    void printJourneyStep(Node* match, Node* other, const string& teamName) const
    {
        if (!isMatch(match))
            return;

        string opponent = isDecided(other) ? competitor(other) : "TBD";
        string outcome = "pending";
        if (!match->winner.empty())
        {
            if (match->winner == teamName)
                outcome = "won";
            else
                outcome = "lost";
        }

        cout << "Match " << match->nodeID << " (" << roundName(match)<< "): vs " << opponent << " - " << outcome << '\n';
    }

    Node* findLCA(Node* n, Node* a, Node* b) const
    {
        if (n == nullptr || n == a || n == b)
            return n;

        Node* left = findLCA(n->left, a, b);
        Node* right = findLCA(n->right, a, b);

        if (left != nullptr && right != nullptr)
            return n;
        return left != nullptr ? left : right;
    }

    Node* withdraw(Node* n, const string& teamName, bool& removed, string& advancing,
        int& removedMatchID)
    {
        if (n == nullptr)
            return nullptr;

        if (isMatch(n))
        {
            if (isTeamSlot(n->left) && n->left->teamName == teamName)
            {
                if (!n->winner.empty())
                    return n;

                Node* keep = n->right;
                advancing = competitor(keep);
                removedMatchID = n->nodeID;
                delete n->left;
                n->left = nullptr;
                delete n;
                removed = true;
                return keep;
            }

            if (isTeamSlot(n->right) && n->right->teamName == teamName)
            {
                if (!n->winner.empty())
                    return n;

                Node* keep = n->left;
                advancing = competitor(keep);
                removedMatchID = n->nodeID;
                delete n->right;
                n->right = nullptr;
                delete n;
                removed = true;
                return keep;
            }
        }

        n->left = withdraw(n->left, teamName, removed, advancing, removedMatchID);
        if (removed)
            return n;
        n->right = withdraw(n->right, teamName, removed, advancing, removedMatchID);
        return n;
    }

public:
    Tournament()
    {
        root = nullptr;
    }

    ~Tournament()
    {
        destroy(root);
    }

    void createFinal(int nodeID)
    {
        if (nodeID <= 0)
        {
            cout << "ERROR [InvalidID]: Node ID must be positive.\n";
            return;
        }
        if (root != nullptr)
        {
            cout << "ERROR [AlreadyCreated]: Final already exists.\n";
            return;
        }

        root = new Node(nodeID);
        cout << "Final created (node " << nodeID << ")\n";
    }

    void splitMatch(int nodeID, int leftID, int rightID)
    {
        Node* n = findNode(root, nodeID);
        if (n == nullptr)
        {
            cout << "ERROR [NodeNotFound]: No node with ID " << nodeID << ".\n";
            return;
        }
        if (isMatch(n))
        {
            cout << "ERROR [AlreadyMatch]: Node " << nodeID << " is already a match.\n";
            return;
        }
        if (!n->teamName.empty())
        {
            cout << "ERROR [SlotTaken]: Node " << nodeID<< " already holds " << n->teamName << ".\n";
            return;
        }
        if (leftID <= 0 || rightID <= 0 || leftID == rightID ||
            idExists(root, leftID) || idExists(root, rightID))
        {
            cout << "ERROR [InvalidFeederIDs]: Feeder IDs must be positive, distinct, and unused.\n";
            return;
        }

        n->left = new Node(leftID);
        n->right = new Node(rightID);
        cout << "Node " << nodeID << " is now fed by nodes "<< leftID << " and " << rightID << '\n';
    }

    void assignTeam(int nodeID, const string& teamName, int rating)
    {
        Node* n = findNode(root, nodeID);
        if (n == nullptr)
        {
            cout << "ERROR [NodeNotFound]: No node with ID " << nodeID << ".\n";
            return;
        }
        if (isMatch(n))
        {
            cout << "ERROR [NotATeamSlot]: Node " << nodeID<< " is a match, not a team slot.\n";
            return;
        }
        if (!n->teamName.empty())
        {
            cout << "ERROR [SlotTaken]: Node " << nodeID<< " already holds " << n->teamName << ".\n";
            return;
        }
        if (teamName.empty())
        {
            cout << "ERROR [IncompleteInfo]: Team name must not be empty.\n";
            return;
        }
        if (rating <= 0)
        {
            cout << "ERROR [IncompleteInfo]: Rating must be positive.\n";
            return;
        }
        if (teamNameExists(root, teamName))
        {
            cout << "ERROR [DuplicateTeam]: " << teamName<< " is already in the tournament.\n";
            return;
        }

        n->teamName = teamName;
        n->rating = rating;
        cout << teamName << " (" << rating << ") placed in slot " << nodeID << '\n';
    }

    void checkReady() const
    {
        int empty = countEmptySlots(root);
        if (empty == 0)
            cout << "Bracket ready\n";
        else
            cout << "Bracket incomplete: " << empty << " empty slot(s).\n";
    }

    void printBracket() const
    {
        if (root == nullptr)
        {
            cout << "Bracket is empty.\n";
            return;
        }
        int deepest = deepestTeamDepth(root, 0);
        printBracket(root, 0, deepest);
    }

    void printLevels() const
    {
        if (root == nullptr)
        {
            cout << "Bracket is empty.\n";
            return;
        }

        int maxDepth = depthFromRoot(root, root->nodeID, 0);
        (void)maxDepth;
        int deepest = deepestTeamDepth(root, 0);

        for (int level = 0; level <= deepest; level++)
        {
            bool first = true;
            cout << "Level " << level << ": ";
            printAtLevel(root, 0, level, first);
            cout << '\n';
        }
    }

    void printFixtures() const
    {
        cout << "Fixtures: ";
        bool first = true;
        printFixturesPostorder(root, first);
        if (first)
            cout << "(no matches)";
        cout << endl;
    }

    void printMeasures() const
    {
        int deepest = deepestTeamDepth(root, 0);
        string champion;
        int rating = 0;
        predict(root, champion, rating);

        cout << "Teams: " << countTeams(root) << '\n';
        cout << "Matches: " << countMatches(root) << '\n';
        cout << "Rounds: " << heightMatches(root) << '\n';
        cout << "Byes: " << countByes(root, 0, deepest) << '\n';
        cout << "Predicted champion: "<< (champion.empty() ? "TBD" : champion) << '\n';
    }

    void recordResult(int nodeID, const string& winnerName)
    {
        Node* n = findNode(root, nodeID);
        if (n == nullptr)
        {
            cout << "ERROR [NodeNotFound]: No node with ID " << nodeID << ".\n";
            return;
        }
        if (isTeamSlot(n))
        {
            cout << "ERROR [NotAMatch]: Node " << nodeID<< " is a team slot, not a match.\n";
            return;
        }
        if (!n->winner.empty())
        {
            cout << "ERROR [AlreadyRecorded]: Match " << nodeID<< " already has a winner (" << n->winner << ").\n";
            return;
        }
        if (!isDecided(n->left))
        {
            cout << "ERROR [NotReady]: Match " << nodeID << " cannot be played yet because ";
            if (isMatch(n->left))
                cout << "Match " << n->left->nodeID;
            else
                cout << "slot " << n->left->nodeID;
            cout << " is undecided.\n";
            return;
        }
        if (!isDecided(n->right))
        {
            cout << "ERROR [NotReady]: Match " << nodeID << " cannot be played yet because ";
            if (isMatch(n->right))
                cout << "Match " << n->right->nodeID;
            else
                cout << "slot " << n->right->nodeID;
            cout << " is undecided.\n";
            return;
        }

        string leftName = competitor(n->left);
        string rightName = competitor(n->right);
        int leftRating = competitorRating(n->left);
        int rightRating = competitorRating(n->right);
        string loser;
        int winnerRating = 0;
        int loserRating = 0;

        if (winnerName == leftName)
        {
            loser = rightName;
            winnerRating = leftRating;
            loserRating = rightRating;
        }
        else if (winnerName == rightName)
        {
            loser = leftName;
            winnerRating = rightRating;
            loserRating = leftRating;
        }
        else
        {
            cout << "ERROR [InvalidWinner]: " << winnerName<< " is not playing in Match " << nodeID << ".\n";
            return;
        }

        n->winner = winnerName;
        n->winnerRating = winnerRating;
        cout << "Match " << nodeID << ": " << winnerName << " beat " << loser;
        if (winnerRating < loserRating)
            cout << " (UPSET: rating " << winnerRating << " beat " << loserRating << ")";
        cout << endl;

        if (n == root)
            cout << "CHAMPION: " << winnerName << '\n';
    }

    void withdrawTeam(const string& teamName)
    {
        Node* team = findTeam(root, teamName);
        if (team == nullptr)
        {
            cout << "ERROR [TeamNotFound]: No team named " << teamName << ".\n";
            return;
        }

        Node* parent = nullptr;
        findParent(root, team, parent);
        if (parent == nullptr)
        {
            cout << "ERROR [CannotWithdraw]: Root team slot has no feeder match.\n";
            return;
        }

        if (!isMatch(parent))
        {
            cout << "ERROR [InvalidBracket]: Team's parent is not a match.\n";
            return;
        }

        if (!parent->winner.empty())
        {
            cout << "ERROR [AlreadyPlayed]: " << teamName << " has already played in Match "<< parent->nodeID << " and cannot withdraw.\n";
            return;
        }

        bool removed = false;
        string advancing;
        int removedMatchID = -1;
        root = withdraw(root, teamName, removed, advancing, removedMatchID);

        if (removed)
        {
            cout << teamName << " withdrew. Match " << removedMatchID<< " removed; " << (advancing.empty() ? "the other feeder" : advancing)<< " advances with a bye.\n";
        }
        else
            cout << "ERROR [WithdrawalFailed]: Could not withdraw " << teamName << ".\n";
    }

    void teamJourney(const string& teamName) const
    {
        Node* team = findTeam(root, teamName);
        if (team == nullptr)
        {
            cout << "ERROR [TeamNotFound]: No team named " << teamName << ".\n";
            return;
        }

        cout << teamName << " (" << team->rating << ") journey:\n";
        string eliminatedRound;
        int result = printJourneyUp(root, team, teamName, eliminatedRound);

        if (result == 2)
            cout << teamName << " was eliminated in the " << eliminatedRound << ".\n";
        else if (root != nullptr && !root->winner.empty() && root->winner == teamName)
            cout << teamName << " is the CHAMPION.\n";
    }

    void firstMeeting(const string& teamA, const string& teamB) const
    {
        if (teamA == teamB)
        {
            cout << "ERROR [SameTeam]: Choose two different teams.\n";
            return;
        }

        Node* a = findTeam(root, teamA);
        Node* b = findTeam(root, teamB);

        if (a == nullptr)
        {
            cout << "ERROR [TeamNotFound]: No team named " << teamA << ".\n";
            return;
        }
        if (b == nullptr)
        {
            cout << "ERROR [TeamNotFound]: No team named " << teamB << ".\n";
            return;
        }

        Node* meeting = findLCA(root, a, b);
        if (meeting == nullptr || !isMatch(meeting))
        {
            cout << "ERROR [NoMeeting]: These teams have no shared match in the current bracket.\n";
            return;
        }

        cout << teamA << " and " << teamB << " can first meet in Match "<< meeting->nodeID << " (" << roundName(meeting) << ").\n";
    }
};


int main()
{

    Tournament tournament;

    tournament.createFinal(100);
    tournament.splitMatch(100, 200, 300);
    tournament.splitMatch(200, 400, 500);
    tournament.splitMatch(300, 600, 700);

    tournament.assignTeam(400, "Falcons", 86);
    tournament.assignTeam(500, "Warriors", 78);
    tournament.assignTeam(600, "Panthers", 91);
    tournament.assignTeam(700, "Lions", 83);

    cout << "\nChecking readiness:\n";
    tournament.checkReady();

    cout << "\nTournament bracket:\n";
    tournament.printBracket();

    cout << "\nBracket levels:\n";
    tournament.printLevels();

    cout << "\nFixtures:\n";
    tournament.printFixtures();

    cout << "\nTournament measures:\n";
    tournament.printMeasures();

    cout << "\nTeam journey:\n";
    tournament.teamJourney("Falcons");

    cout << "\nFirst possible meeting:\n";
    tournament.firstMeeting("Falcons", "Lions");

    cout << "\nRecording match results:\n";
    tournament.recordResult(200, "Falcons");
    tournament.recordResult(300, "Panthers");
    tournament.recordResult(100, "Panthers");

    cout << "\nFinal bracket after results:\n";
    tournament.printBracket();

    cout << "\nFinal tournament measures:\n";
    tournament.printMeasures();

    return 0;
}
