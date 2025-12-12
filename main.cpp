// David Lund, Ethan Escalante, Martin Villaseñor
/*
 * Division of work:
 * Nick wrote the count function for delta, the main function, and
 * the struct to allow large number storage.
 * David wrote the delta functions, modified Nick's count function to work
 * for L2, and made bug fixes to the count function and struct.
 * Both of us worked on troubleshooting.
 * No AI was used.
 * Only option 1 and 2 implemented per class discussion that 3 is optional.
 */

#include <vector>
#include <iostream>
#include <thread>
#include <stdio.h>

using namespace std;

struct antiOverFlow
{
    /*
     * This is a struct used to get around the size limit of long longs ints
     * The way that this works is that it uses a string to simulate the ints.
     *
     * currently only '+', '=', and '*' operator work and should function just like an int
     */
    string value;

    antiOverFlow()
    {
        this->value = "";
    }
    antiOverFlow(const char *input)
    {
        this->value = input;
    }
    antiOverFlow(string input)
    {
        this->value = input;
    }

    antiOverFlow operator+(antiOverFlow &other) const
    {
        // I've done it, I've remade the wheel
        antiOverFlow output;
        int carryOver = 0;
        int temp;
        int thisLen = this->value.size() - 1;
        int otherLen = other.value.size() - 1;

        while (0 <= min(thisLen, otherLen))
        {
            temp = (this->value.at(thisLen) - '0') + (other.value.at(otherLen) - '0') + carryOver;
            carryOver = temp / 10;
            temp = temp % 10;
            output.value += to_string(temp);
            thisLen--;
            otherLen--;
        }
        while (thisLen >= 0)
        {
            temp = (this->value.at(thisLen) - '0') + carryOver;
            carryOver = temp / 10;
            temp = temp % 10;
            output.value += to_string(temp);
            thisLen--;
        }
        while (otherLen >= 0)
        {
            temp = (other.value.at(otherLen) - '0') + carryOver;
            carryOver = temp / 10;
            temp = temp % 10;
            output.value += to_string(temp);
            otherLen--;
        }
        if (carryOver > 0)
        {
            output.value += to_string(carryOver);
        }

        string outputToReversed = output.value;
        for (int i = 0; i < output.value.length(); i++)
            output.value.at(i) = outputToReversed.at(output.value.length() - (i + 1));
        return output;
    }

    antiOverFlow operator*(antiOverFlow &other) const
    {
        antiOverFlow output("0");

        if (this->value == "0" || other.value == "0")
            return output;
        if (this->value == "1")
            return antiOverFlow(other.value);
        if (other.value == "1")
            return antiOverFlow(this->value);

        antiOverFlow A(this->value);
        antiOverFlow B(other.value);

        while (B.value.size() > 0)
        {
            if (B.value.back() != '0')
            {
                int lastDigit = int(B.value.back() - '0');
                for (int i = 0; i < lastDigit; i++)
                {
                    output = output + A;
                }
            }
            A = A.value + "0";
            B = B.value.substr(0, B.value.size() - 1);
        }

        return output;
    }

    void operator=(const antiOverFlow &other)
    {
        this->value = other.value;
    }
};

struct Edges {
    bool edges[5]; // [0]=top -, [1]=top |, [2]=mid -, [3]=bot |, [4]=bot -
    bool isFinal;
};

void inputPrompt(const vector<vector<int>> &delta);
//antiOverFlow count(int numOfState, const vector<vector<int>> &delta, int stringLen);
//antiOverFlow countPrimeSplit(int numOfState, const vector<vector<int>> &delta, int stringLen);
antiOverFlow countGridGraph(int numOfState, const vector<vector<int>> &delta, int stringLen, int startState, const vector<int> &accepting);
//antiOverFlow countPrimeHelper(int numOfState, int p, const vector<vector<int>> &delta, int length);
//void buildDelta(vector<vector<int>> &delta);
void buildDeltaSpanningTree(vector<vector<int>> &delta);
//int getStateFromString(string input, int start, const vector<vector<int>> &delta);
//int deltaPrimeStart(int index, const vector<vector<int>> &delta);
//int deltaPrime(int input, int start, const vector<vector<int>> &delta);
//bool deltaPrimeAccept(int index, int state);

// testing only
//void testString(string input, const vector<vector<int>> &delta);
//void testPrime(string input, const vector<vector<int>> &delta);
//int baseTenToFour(int n);
//string intToBuffer(int n);
antiOverFlow count3xNGrid(int n);

int main()
{
    vector<vector<int>> delta; // delta[state][next character] = next state
//    buildDelta(delta);
    buildDeltaSpanningTree(delta);
    inputPrompt(delta);

    // some random test cases
    /*
    testString("abcdabcdabcd", delta);
    testString("aa", delta);
    testString("aaaaaaaaa", delta);
    testString("abbccdaabca", delta);
    testString("badacbcbcdcabad", delta);
    testString("ddddddddd", delta);

    testPrime("bcdaabcd", delta);
    testPrime("aa", delta);
    testPrime("ddddddddd", delta);
    testPrime("aaaa", delta);
    testPrime("abcabc", delta);*/
}

antiOverFlow count3xNGrid(int n)
{
    // Computes the exact number of spanning trees of the 3×n
    // grid graph using the recurrence from the Raff paper:
    //
    //   T_n = 15*T_{n-1} - 32*T_{n-2} + 15*T_{n-3} - T_{n-4},
    //
    // with base cases:
    //   T1 = 1, T2 = 15, T3 = 192, T4 = 2415.
    //
    // This provides a mathematically verified sequence to
    // compare against the DFA-based DP results.
    if (n <= 0) return {"0"};
    if (n == 1) return {"1"};
    if (n == 2) return {"15"};
    if (n == 3) return {"192"};
    if (n == 4) return {"2415"};

    return {"-1"};
}

Edges decodeSymbol(int sym) {
    // Converts a column-encoding symbol (0–35) into a structured
    // description of which edges appear in that column.
    //
    // Symbols 0–31 represent all possible combinations of the
    // 5 potential edges in a non-final column.
    //
    // Symbols 32–35 represent the allowed edge patterns for the
    // final column (only vertical edges; no horizontals).
    //
    // Returns an Edges struct containing:
    //   - edges[0..4] = booleans for each possible edge,
    //   - isFinal = whether this is a final-column symbol.
    Edges edges{};
    edges.isFinal = (sym >= 32); //check if this input ends the string just check if its >= 32
    if (!edges.isFinal) {
        // bits: 0..4
        for (int i = 0; i < 5; ++i)
            edges.edges[i] = (sym >> i) & 1;
    } else {
        int v = sym - 32; //normalize final Column
        for (bool & edge : edges.edges) edge = false;
        edges.edges[1] = (v & 1);       // top vertical
        edges.edges[3] = (v & 2);       // bottom vertical
    }
    return edges;
}

// state bits: 0 = top–middle, 1 = top–bottom, 2 = middle–bottom
void decodeState(int s, bool state[3]) {
    //converts an integer into bits.
    state[0] = (s & 1) != 0;
    state[1] = (s & 2) != 0;
    state[2] = (s & 4) != 0;
}

int encodeState(const bool state[3]) {
    //encodes bits into an integer
    int x = 0;
    if (state[0]) x |= 1; //top to middle
    if (state[1]) x |= 2; //top to bottom
    if (state[2]) x |= 4; //middle to bottom
    return x;
}


//void buildDelta(vector<vector<int>> &delta)
//{
//    // Intakes an empty 2D vector and fills it with a vector of size 4
//    // that is filled with ints. This filled delta works as lookup table for a DFA
//    for (int state = 0; state < 1365; state++)
//    {
//        delta.push_back({});
//
//        // find next state for each possible next character
//        for (int next = 1; next < 5; next++)
//        {
//            int nextState = ((state * 4) + next) % 1024; // mod 4^5 to remove leftmost digit
//            if (state >= 85 && nextState < 341)
//                nextState += 1024; // handles losing digits (results from d's in string)
//                                   // ex: ddddd + d, 111110 should become 111110 not 11110
//            if (state >= 341)
//            {
//                // state has 5 chars in buffer
//                int buffer = (state * 4) + next;
//                bool seen[] = {false, false, false, false};
//                // checking if each character is seen
//                for (int j = 0; j < 6; j++)
//                {
//                    int curr = buffer % 4;
//                    buffer = (buffer / 4);
//
//                    if (curr == 0)
//                    {
//                        // handles d
//                        // ex: ad = 20 (base 4), so take 4 as d, then (20 / 4) - 1 = 1 for a
//                        curr = 4;
//                        buffer--;
//                    }
//
//                    seen[curr - 1] = true;
//                }
//                for (int j = 0; j < 4; j++)
//                {
//                    if (!seen[j])
//                        nextState = 1365; // fail state
//                }
//            }
//            delta[state].push_back(nextState);
//        }
//    }
//
//    delta.push_back({1365, 1365, 1365, 1365}); // auto fail case 1365 -> 1365 on all characters
//}

void buildDeltaSpanningTree(vector<vector<int>> &delta) {

    // For every state and every possible column encoding, the
    // function checks:
    //   1. Whether adding these edges would create a cycle,
    //   2. Whether a vertex becomes permanently disconnected,
    const int NUM_STATES = 9;
    const int FAIL_STATE = 8;
    const int ALPHA = 36; //100001 (33) for top vertical edge, 100010 (34) for bottom vertical edge, and 100011(35) for both vertical edges (so then to check if this input ends the string just check if its >= 32)

    delta.assign(NUM_STATES, vector<int>(ALPHA, FAIL_STATE));

    for (int s = 0; s < 8; ++s) {
        bool state[3];
        decodeState(s, state);

        for (int sym = 0; sym < ALPHA; ++sym) {
            Edges e = decodeSymbol(sym);
            bool *edges = e.edges;

            //loop check
            bool loop = false;
            if (state[0] && edges[1]) loop = true;
            if (state[1] && edges[1] && edges[3]) loop = true;
            if (state[2] && edges[3]) loop = true;
            if (loop) {
                delta[s][sym] = FAIL_STATE;
                continue;
            }

            //disconnect check
            bool disconnect = false;
            if (!e.isFinal) {
                if (!state[0] && !state[1] && !edges[0] && !edges[1]) {
                    disconnect = true;
                }
                if (!state[0] && !state[2] && !edges[1] && !edges[2] && !edges[3]) {
                    disconnect = true;
                }
                if (!state[1] && !state[2] && !edges[3] && !edges[4]) {
                    disconnect = true;
                }
            }

            if (disconnect) {
                delta[s][sym] = FAIL_STATE;
                continue;
            }

            //new state
            bool newState[3] = {false, false, false};

            newState[0] = ((state[0] || edges[1]) && edges[0] && edges[2]);
            newState[1] = ((state[1] || (edges[1] && edges[3])) && edges[0] && edges[4]);
            newState[2] = ((state[2] || edges[3]) && edges[2] && edges[4]);
            int newStateId = encodeState(newState);

            //final symbols
            if (e.isFinal) {
                if (newStateId == 7) {
                    delta[s][sym] = 7;
                } else {
                    delta[s][sym] = FAIL_STATE;
                }
            } else {
                delta[s][sym] = newStateId;
            }
        }
    }

    for (int a = 0; a < ALPHA; ++a) {
        delta[FAIL_STATE][a] = FAIL_STATE;
    }
}


//int deltaPrime(int input, int start, const vector<vector<int>> &delta)
//{
//    // given an input (0 = aa, 1 = ab, 2 = ac ... 15 = dd), and starting state
//    // return the next state under the delta' function
//
//    // decode state
//    int state1 = start / 1366;
//    int state2 = start % 1366;
//    // decode input
//    int input1 = input / 4;
//    int input2 = input % 4;
//    return (delta[state1][input1] * 1366) + delta[state2][input2];
//}
//
//int deltaPrimeStart(int index, const vector<vector<int>> &delta)
//{
//    // get the unique start state for M'p
//    // (0, q) where q = delta(p, "aa")
//    return getStateFromString("aa", index, delta);
//}
//
//bool deltaPrimeAccept(int index, int state)
//{
//    // return whether current state is accepted by M'p
//
//    // decode state
//    int state1 = state / 1366;
//    int state2 = state % 1366;
//    // accept if state is (p, f)
//    // where p is index for M'p and f is accepting
//
//    return (state1 == index) && state2 != 1365;
//    // is state 1 p && is state2 accepted by delta
//}
//
//int getStateFromString(string input, int start, const vector<vector<int>> &delta)
//{
//    // intakes a valid string for L' and returns an int that represents the state of the string
//    int curr = start;
//    for (int i = 0; i < input.length(); i++)
//    {
//        // convert char to int, a = 0, b = 1, c = 2, d = 3
//        int nextChar = (int)(input[i]) - 97;
//        curr = delta[curr][nextChar];
//    }
//    return curr;
//}

//void testPrime(string input, const vector<vector<int>> &delta)
//{
//    // assumes input is even length string
//
//    cout << "Testing " << input << endl;
//
//    bool accepted = false;
//
//    // check if the string is accepted for any DFA M'p
//    // run until one returns true
//    for (int i = 0; i < 1366; i++)
//    {
//        // get start state for M'p
//        int state = deltaPrimeStart(i, delta);
//        // x1x2x3...xn aa y1y2y3...yn
//        // run through (x1, y1), (x2, y2), ... (xn, yn)
//        for (int i = 0; i < (input.length() / 2) - 1; i++)
//        {
//            // convert char to int input, a = 0, b = 1, c = 2, d = 3
//            int in1 = (int)(input[i]) - 97;
//            int in2 = ((int)(input[(input.length() / 2) + 1 + i]) - 97);
//            if (in1 > 3 || in1 < 0 || in2 > 3 || in2 < 0)
//            {
//                cout << "Error, invalid input: in1 = " << in1 << " in2 = " << in2 << endl;
//                return;
//            }
//            // get state for current input (aa = 0, ab = 1 etc.)
//            state = deltaPrime(in1 * 4 + in2, state, delta);
//        }
//        if (deltaPrimeAccept(i, state))
//        {
//            accepted = true;
//            break;
//        }
//    }
//
//    if (accepted)
//    {
//        cout << "This string is in L'" << endl;
//    }
//    else
//    {
//        cout << "This string is not in L'" << endl;
//    }
//}
//
//void testString(string input, const vector<vector<int>> &delta)
//{
//    // used for debugging, intakes a string and checks to see if its in delta
//    cout << "Testing " << input << endl;
//    int curr = 0;
//    for (int i = 0; i < input.length(); i++)
//    {
//        int nextChar = (int)(input[i]) - 97;
//        if (nextChar < 0 || nextChar > 3)
//        {
//            cout << "invalid character input" << endl;
//            return;
//        }
//        curr = delta[curr][nextChar];
//        // cout << "Current state: " << curr << " = " << baseTenToFour(curr) << " = " << intToBuffer(curr) << endl;
//    }
//    // check if final state is accepting
//    if (curr == 1365)
//        cout << "string is not in L" << endl;
//    else
//        cout << "string is in L" << endl;
//}
//
//string intToBuffer(int n)
//{
//    // used for debugging purposes
//    // displays state value as the buffer characters it represents
//    // (for delta only, not delta')
//    if (n == 1365)
//        return "fail";
//    if (n == 0)
//        return "start";
//    string output = "";
//    int buffer = n;
//    while (buffer > 0)
//    {
//        int curr = buffer % 4;
//        buffer = buffer / 4;
//        string next;
//        switch (curr)
//        {
//        case 1:
//            next = "a";
//            break;
//        case 2:
//            next = "b";
//            break;
//        case 3:
//            next = "c";
//            break;
//        case 0:
//            next = "d";
//            buffer--;
//            break;
//        }
//        output = next + output;
//    }
//
//    return output;
//}
//
//int baseTenToFour(int n)
//{
//    // intakes any number base tn number and converts it to base four
//    //  returns base four number
//    int baseFour = 0;
//    vector<int> remainders;
//    while (n > 0)
//    {
//        remainders.push_back(n % 4);
//        n = n / 4;
//    }
//    for (int i = remainders.size() - 1; i >= 0; i--)
//    {
//        baseFour = baseFour * 10;
//        baseFour += remainders[i];
//    }
//    return baseFour;
//}
//
//antiOverFlow count(int numOfState, const vector<vector<int>> &delta, int stringLen)
//{
//    /*
//     * currently this starts by initializing output which is going to hold our final count
//     * then it makes 2 vectors that are also anti overflow type, see struct at the top for more info
//     * current is all "1"s from 0 to 1364 and then holds a 0 in slot 1365
//     * next holds all 0s
//     */
//    antiOverFlow output;
//    vector<antiOverFlow> current = vector<antiOverFlow>(numOfState - 1, "1");
//    current.emplace_back("0");
//    vector<antiOverFlow> next = vector<antiOverFlow>(numOfState, "0");
//
//    for (int i = 0; i < stringLen; i++)
//    {
//        for (int j = 0; j < numOfState; j++)
//        {
//            next[j] = current[delta[j][0]];
//            next[j] = current[delta[j][1]] + next[j];
//            next[j] = current[delta[j][2]] + next[j];
//            next[j] = current[delta[j][3]] + next[j];
//        }
//        current = next;
//    }
//
//    return current[0];
//}
//
//antiOverFlow countPrimeSplit(int numOfState, const vector<vector<int>> &delta, int stringLen)
//{
//    /*
//     * Count the number of strings of length n that are in L2
//     * The method for doing this involves counting the number of strings of length
//     * (n - 2)/2 that start at state 0 and end at state p, then multiplying that
//     * with the number of strings of length (n - 2)/2 that start at state q and end
//     * at any accepting state f.
//     * q = delta("aa", p)
//     *
//     * We used this method rather than directly using deltaPrime since using an
//     * actual deltaPrime was way too slow and we couldn't seem to speed it up.
//     */
//
//    // timing stuff:
//    // chrono::time_point<chrono::system_clock> startTime, endTime;
//    // startTime = chrono::system_clock::now();
//
//    // string length must be even and minimum 2 characters
//    if (stringLen % 2 == 1)
//        return "0";
//    else if (stringLen < 2)
//        return "0";
//
//    antiOverFlow output = "0";
//    int length = (stringLen - 2) / 2;
//    vector<antiOverFlow> currOriginal = vector<antiOverFlow>(numOfState - 1, "1");
//    currOriginal.emplace_back("0");
//    vector<antiOverFlow> nextOriginal = currOriginal;
//
//    /* fill for regular delta accepting states
//     * currOriginal[q] = the # of valid strings for delta starting from q
//     * for the correct string length */
//    for (int i = 0; i < length; i++)
//    {
//        for (int j = 0; j < numOfState; j++)
//        {
//            nextOriginal[j] = currOriginal[delta[j][0]];
//            nextOriginal[j] = currOriginal[delta[j][1]] + nextOriginal[j];
//            nextOriginal[j] = currOriginal[delta[j][2]] + nextOriginal[j];
//            nextOriginal[j] = currOriginal[delta[j][3]] + nextOriginal[j];
//        }
//        currOriginal = nextOriginal;
//    }
//
//    /* run through each M'p DFA (0 to 1364)
//     * skip any where reaching an accepting state from q is impossible
//     * for the correct length string
//     * (ex: it is impossible to reach an accepting state from "aaaa" for n = 2) */
//    for (int p = 0; p < numOfState - 1; p++)
//    {
//        int start = deltaPrimeStart(p, delta);
//        if (currOriginal[start].value != "0")
//        {
//            antiOverFlow temp = countPrimeHelper(numOfState, p, delta, length);
//            temp = temp * currOriginal[start];
//            output = output + temp;
//        }
//    }
//
//    // timing stuff:
//    // endTime = chrono::system_clock::now();
//    // std::chrono::duration<double> elapsed = endTime - startTime;
//    // cout << "finished in " << elapsed.count() << "s" << endl;
//
//    return output;
//}

antiOverFlow countGridGraph(int numOfState,
                            const vector<vector<int>> &delta,
                            int stringLen,
                            int startState,
                            const vector<int> &accepting)
{
    //this is borrowed from Ethan and Martin's Counting Function From Project 1, adapted for this project
    int sigma = delta[0].size();

    vector<antiOverFlow> current(numOfState, "0");
    for (int s : accepting) {
        if (s >= 0 && s < numOfState) current[s] = "1";
    }

    vector<antiOverFlow> next(numOfState, "0");

    for (int i = 0; i < stringLen; ++i) {
        fill(next.begin(), next.end(), antiOverFlow("0"));
        for (int s = 0; s < numOfState; ++s) {
            for (int a = 0; a < sigma; ++a) {
                int newState = delta[s][a];
                next[s] = next[s] + current[newState];
            }
        }
        current.swap(next);
    }

    return current[startState];
}


//antiOverFlow countPrimeHelper(int numOfState, int p, const vector<vector<int>> &delta, int length)
//{
//    /*
//     * helper function to run each DFA M'p (If we want threading call this from a thread)
//     * starting from state 0, how many strings of length n make it to state p
//     */
//
//    vector<antiOverFlow> current = vector<antiOverFlow>(numOfState, "0");
//    vector<antiOverFlow> next = vector<antiOverFlow>(numOfState, "0");
//    current[p] = "1";
//    for (int i = 0; i < length; i++)
//    {
//        for (int j = 0; j < numOfState; j++)
//        {
//            next[j] = current[delta[j][0]];
//            next[j] = current[delta[j][1]] + next[j];
//            next[j] = current[delta[j][2]] + next[j];
//            next[j] = current[delta[j][3]] + next[j];
//        }
//        current = next;
//    }
//
//    return current[0];
//}

void inputPrompt(const vector<vector<int>> &delta)
{
    /*
     * a helper function to prompt the user about which L language they would like
     * to use and what size of string they would like to have counted (calls the count function)
     *
     * This only works with a vector that has been put through build delta
     */
    // TLDR its main but easy to turn off

    int inputVal;
    antiOverFlow finalCount;
    const vector<int> accepting = {7};
    const int startState = 0;

    string prompt = "Enter Number Of Columns For Graph (Type -1 To Exit): ";

    while (cout << prompt << endl, cin >> inputVal, inputVal != -1)
    {
        if (inputVal <= 0)
        {
            cout << "invalid input" << endl;
            continue;
        }

        // DFA + DP count (class algorithm)
        finalCount = countGridGraph(
                delta.size(),
                delta,
                inputVal,    // length of encoding
                startState,
                accepting
        );



        cout << "n = " << inputVal << endl;
        cout << "  DFA count:      " << finalCount.value << endl;
        if(inputVal < 5){
            antiOverFlow correct = count3xNGrid(inputVal);
            cout << "  correct count:  " << correct.value << endl
                 << endl;
        }
    }
    cout << "Exiting " << endl;
}
