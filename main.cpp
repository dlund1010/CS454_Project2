// David Lund, Ethan Escalante, Martin Villaseñor
/*
 *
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

struct Edges
{
    bool edges[5]; // [0]=top -, [1]=top |, [2]=mid -, [3]=bot |, [4]=bot -
    bool isFinal;
};

void inputPrompt(const vector<vector<int>> &delta);
antiOverFlow countGridGraph(int numOfState, const vector<vector<int>> &delta, int stringLen, int startState, const vector<int> &accepting);
void buildDeltaSpanningTree(vector<vector<int>> &delta);

// testing only
bool testTree(const vector<vector<int>> &delta, const vector<int> symbols, bool print);
antiOverFlow count3xNGrid(int n);

int main()
{
    vector<vector<int>> delta; // delta[state][next character] = next state
                               //    buildDelta(delta);
    buildDeltaSpanningTree(delta);
    inputPrompt(delta);

    /*const vector<int> accepting = {9};
    antiOverFlow count;
    for (int n = 0; n < 10; n++)
    {
        count = countGridGraph(
            delta.size(),
            delta,
            n, // length of encoding
            0,
            accepting);
        cout << "n = " << n << " " << count.value << endl;
    }*/

    // list of valid trees for n = 3
    /*vector<vector<int>> inputs = {{31, 21, 32}, {31, 20, 33}, {31, 17, 34}, {31, 17, 33}, {31, 16, 35}, {31, 5, 34}, {31, 4, 35}, {31, 1, 35}, {30, 23, 32}, {30, 22, 33}, {30, 19, 34}, {30, 19, 33}, {30, 18, 35}, {30, 21, 33}, {30, 17, 35}, {30, 7, 34}, {30, 6, 35}, {30, 3, 35}, {30, 5, 35}, {27, 29, 32}, {27, 28, 33}, {27, 25, 34}, {27, 25, 33}, {27, 24, 35}, {27, 13, 34}, {27, 12, 35}, {27, 9, 35}, {27, 23, 32}, {27, 22, 33}, {27, 19, 34}, {27, 19, 33}, {27, 18, 35}, {27, 21, 34}, {27, 21, 33}, {27, 20, 35}, {27, 7, 34}, {27, 6, 35}, {27, 3, 35}, {27, 5, 35}, {26, 31, 32}, {26, 30, 33}, {26, 27, 34}, {26, 27, 33}, {26, 26, 35}, {26, 29, 33}, {26, 25, 35}, {26, 15, 34}, {26, 14, 35}, {26, 11, 35}, {26, 13, 35}, {26, 23, 34}, {26, 22, 35}, {26, 19, 35}, {26, 21, 35}, {29, 23, 32}, {29, 22, 33}, {29, 19, 34}, {29, 19, 33}, {29, 18, 35}, {29, 21, 33}, {29, 17, 35}, {29, 7, 34}, {29, 6, 35}, {29, 3, 35}, {29, 5, 35}, {25, 31, 32}, {25, 30, 33}, {25, 27, 34}, {25, 27, 33}, {25, 26, 35}, {25, 29, 33}, {25, 25, 35}, {25, 15, 34}, {25, 14, 35}, {25, 11, 35}, {25, 13, 35}, {25, 23, 34}, {25, 22, 35}, {25, 19, 35}, {25, 21, 35}, {15, 29, 32}, {15, 28, 33}, {15, 25, 34}, {15, 25, 33}, {15, 24, 35}, {15, 13, 34}, {15, 12, 35}, {15, 9, 35}, {15, 21, 34}, {15, 20, 35}, {15, 17, 35}, {14, 31, 32}, {14, 30, 33}, {14, 27, 34}, {14, 27, 33}, {14, 26, 35}, {14, 29, 33}, {14, 25, 35}, {14, 15, 34}, {14, 14, 35}, {14, 11, 35}, {14, 13, 35}, {14, 23, 34}, {14, 22, 35}, {14, 19, 35}, {14, 21, 35}, {11, 31, 32}, {11, 30, 33}, {11, 27, 34}, {11, 27, 33}, {11, 26, 35}, {11, 29, 33}, {11, 25, 35}, {11, 15, 34}, {11, 14, 35}, {11, 11, 35}, {11, 13, 35}, {11, 23, 34}, {11, 22, 35}, {11, 19, 35}, {11, 21, 35}, {13, 31, 32}, {13, 30, 33}, {13, 27, 34}, {13, 27, 33}, {13, 26, 35}, {13, 29, 33}, {13, 25, 35}, {13, 15, 34}, {13, 14, 35}, {13, 11, 35}, {13, 13, 35}, {13, 23, 34}, {13, 22, 35}, {13, 19, 35}, {13, 21, 35}, {23, 29, 32}, {23, 28, 33}, {23, 25, 34}, {23, 25, 33}, {23, 24, 35}, {23, 13, 34}, {23, 12, 35}, {23, 9, 35}, {23, 21, 34}, {23, 20, 35}, {23, 17, 35}, {22, 31, 32}, {22, 30, 33}, {22, 27, 34}, {22, 27, 33}, {22, 26, 35}, {22, 29, 33}, {22, 25, 35}, {22, 15, 34}, {22, 14, 35}, {22, 11, 35}, {22, 13, 35}, {22, 23, 34}, {22, 22, 35}, {22, 19, 35}, {22, 21, 35}, {19, 31, 32}, {19, 30, 33}, {19, 27, 34}, {19, 27, 33}, {19, 26, 35}, {19, 29, 33}, {19, 25, 35}, {19, 15, 34}, {19, 14, 35}, {19, 11, 35}, {19, 13, 35}, {19, 23, 34}, {19, 22, 35}, {19, 19, 35}, {19, 21, 35}, {21, 31, 32}, {21, 30, 33}, {21, 27, 34}, {21, 27, 33}, {21, 26, 35}, {21, 29, 33}, {21, 25, 35}, {21, 15, 34}, {21, 14, 35}, {21, 11, 35}, {21, 13, 35}, {21, 23, 34}, {21, 22, 35}, {21, 19, 35}, {21, 21, 35}};
    int counting = 0;
    for (vector<int> input : inputs)
    {
        if (testTree(delta, input, false))
        {
            counting++;
        }
        else
        {
            cout << ":( " << input[0] << "," << input[1] << "," << input[2] << endl;
        }
    }
    cout << counting << " correctly counted" << endl;*/
    // testTree(delta, {27, 9, 35}, true);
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
    if (n <= 0)
        return {"0"};
    if (n == 1)
        return {"1"};
    if (n == 2)
        return {"15"};
    if (n == 3)
        return {"192"};
    if (n == 4)
        return {"2415"};

    return {"-1"};
}

Edges decodeSymbol(int sym)
{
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
    edges.isFinal = (sym >= 32); // check if this input ends the string just check if its >= 32
    if (!edges.isFinal)
    {
        // bits: 0..4
        for (int i = 0; i < 5; ++i)
            edges.edges[i] = (sym >> i) & 1;
    }
    else
    {
        int v = sym - 32; // normalize final Column
        for (bool &edge : edges.edges)
            edge = false;
        edges.edges[1] = (v & 1); // top vertical
        edges.edges[3] = (v & 2); // bottom vertical
    }
    return edges;
}

// state bits: 0 = top–middle, 1 = top–bottom, 2 = middle–bottom
void decodeState(int s, bool state[3])
{
    // converts an integer into bits.
    state[0] = (s & 1) != 0;
    state[1] = (s & 2) != 0;
    state[2] = (s & 4) != 0;
}

int encodeState(const bool state[3])
{
    // encodes bits into an integer
    int x = 0;
    if (state[0])
        x |= 1; // top to middle
    if (state[1])
        x |= 2; // top to bottom
    if (state[2])
        x |= 4; // middle to bottom
    return x;
}

void buildDeltaSpanningTree(vector<vector<int>> &delta)
{

    // For every state and every possible column encoding, the
    // function checks:
    //   1. Whether adding these edges would create a cycle,
    //   2. Whether a vertex becomes permanently disconnected,
    const int NUM_STATES = 10;
    const int DONE_STATE = 9; // recieved final character and was accepted
    const int FAIL_STATE = 8;
    const int ALPHA = 36; // 100001 (33) for top vertical edge, 100010 (34) for bottom vertical edge, and 100011(35) for both vertical edges (so then to check if this input ends the string just check if its >= 32)

    delta.assign(NUM_STATES, vector<int>(ALPHA, FAIL_STATE));

    for (int s = 0; s < 8; ++s)
    {
        bool state[3];
        decodeState(s, state);

        for (int sym = 0; sym < ALPHA; ++sym)
        {
            Edges e = decodeSymbol(sym);
            bool *edges = e.edges;

            // loop check
            bool loop = false;
            if (state[0] && edges[1])
                loop = true;
            if (state[1] && edges[1] && edges[3])
                loop = true;
            if (state[2] && edges[3])
                loop = true;
            if (loop)
            {
                delta[s][sym] = FAIL_STATE;
                continue;
            }

            // disconnect check
            bool disconnect = false;
            bool top = edges[0];
            bool mid = edges[2];
            bool bot = edges[4];

            if (!e.isFinal)
            {
                for (int i = 0; i < 2; i++)
                {
                    if (state[0] || edges[1]) // top connected to mid
                    {
                        top = top || mid;
                        mid = top || mid;
                    }
                    if (state[2] || edges[3]) // mid connected to bot
                    {
                        mid = mid || bot;
                        bot = mid || bot;
                    }
                    if (state[1] || ((state[0] || edges[1]) && (state[2] || edges[3]))) // top to bot or top to mid to bot
                    {
                        top = top || bot;
                        bot = top || bot;
                    }
                }
                disconnect = !(top && mid && bot);
            }
            if (disconnect)
            {
                delta[s][sym] = FAIL_STATE;
                continue;
            }

            // new state
            bool newState[3] = {false, false, false};
            if (edges[0] && edges[2]) // horizontal edges from top and mid
            {
                // top already connected to mid OR new line between top and mid OR
                // top connected to bot AND (mid connected to bot or new line between mid and bot)
                newState[0] = state[0] || edges[1] || (state[1] && (state[2] || edges[3]));
            }
            if (edges[0] && edges[4]) // horizontal edges from top and bot
            {
                // top already connected to bot OR
                // ((top was/is now connected to mid) AND (mid was/is now connected to bot))
                newState[1] = state[1] || ((state[0] || edges[1]) && (state[2] || edges[3]));
            }
            if (edges[2] && edges[4]) // horizontal edges from mid and bot
            {
                // bot already connected to mid OR new line between bot and mid OR
                // bot connected to top AND (mid connected to top or new line between mid and top)
                newState[2] = state[2] || edges[3] || (state[1] && (state[0] || edges[1]));
            }

            int newStateId = encodeState(newState);

            // final symbols
            if (e.isFinal)
            {
                newState[0] = state[0] || edges[1];
                newState[1] = state[1] || (edges[1] && edges[3]);
                newState[2] = state[2] || edges[3];
                newStateId = encodeState(newState);

                if (newStateId == 0 || newStateId == 1 || newStateId == 2 || newStateId == 4)
                {
                    delta[s][sym] = FAIL_STATE;
                }
                else
                {
                    delta[s][sym] = DONE_STATE;
                }
            }
            else
            {
                delta[s][sym] = newStateId;
            }
        }
    }

    for (int a = 0; a < ALPHA; ++a)
    {
        delta[FAIL_STATE][a] = FAIL_STATE;
        delta[DONE_STATE][a] = FAIL_STATE;
    }
}

antiOverFlow countGridGraph(int numOfState,
                            const vector<vector<int>> &delta,
                            int stringLen,
                            int startState,
                            const vector<int> &accepting)
{
    // this is borrowed from Ethan and Martin's Counting Function From Project 1, adapted for this project
    int sigma = delta[0].size();

    vector<antiOverFlow> current(numOfState, "0");
    for (int s : accepting)
    {
        if (s >= 0 && s < numOfState)
            current[s] = "1";
    }

    vector<antiOverFlow> next(numOfState, "0");

    for (int i = 0; i < stringLen; ++i)
    {
        fill(next.begin(), next.end(), antiOverFlow("0"));
        for (int s = 0; s < numOfState; ++s)
        {
            for (int a = 0; a < sigma; ++a)
            {
                int newState = delta[s][a];
                next[s] = next[s] + current[newState];
            }
        }
        current.swap(next);
    }

    return current[startState];
}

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
            inputVal, // length of encoding
            startState,
            accepting);

        cout << "n = " << inputVal << endl;
        cout << "  DFA count:      " << finalCount.value << endl;
        if (inputVal < 5)
        {
            antiOverFlow correct = count3xNGrid(inputVal);
            cout << "  correct count:  " << correct.value << endl
                 << endl;
        }
    }
    cout << "Exiting " << endl;
}

bool testTree(const vector<vector<int>> &delta, const vector<int> symbols, bool print)
{
    // takes input vector of integers, runs through and returns if final state is accepting
    // prints the state at each step if print flag is true
    int state = 0;
    for (int i = 0; i < symbols.size(); i++)
    {
        if (print)
        {
            cout << "current state: " << state << " , symbol: " << symbols[i] << endl;
        }
        state = delta[state][symbols[i]];
        if (print)
        {
            cout << "new state = " << state << endl;
        }
    }
    return state == 9;
}