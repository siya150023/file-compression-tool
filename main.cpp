#include <iostream>
#include <fstream>
#include <queue>
#include <unordered_map>
#include <vector>
#include <string>
#include <bitset>
using namespace std;
 
// ─── Huffman Tree Node ───────────────────────────────────────────────────────
struct Node {
    char ch;
    int freq;
    Node* left;
    Node* right;
    Node(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
};
 
struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;
    }
};
 
// ─── Build frequency map ─────────────────────────────────────────────────────
unordered_map<char, int> buildFrequency(const string& text) {
    unordered_map<char, int> freq;
    for (char c : text) freq[c]++;
    return freq;
}
 
// ─── Build Huffman Tree ──────────────────────────────────────────────────────
Node* buildTree(const unordered_map<char, int>& freq) {
    priority_queue<Node*, vector<Node*>, Compare> pq;
    for (auto& pair : freq)
        pq.push(new Node(pair.first, pair.second));
 
    while (pq.size() > 1) {
        Node* left  = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        Node* parent = new Node('\0', left->freq + right->freq);
        parent->left  = left;
        parent->right = right;
        pq.push(parent);
    }
    return pq.top();
}
 
// ─── Generate encoding map ───────────────────────────────────────────────────
void generateCodes(Node* root, string code, unordered_map<char, string>& codes) {
    if (!root) return;
    if (!root->left && !root->right) {
        codes[root->ch] = code.empty() ? "0" : code;
        return;
    }
    generateCodes(root->left,  code + "0", codes);
    generateCodes(root->right, code + "1", codes);
}
 
// ─── Compress ────────────────────────────────────────────────────────────────
void compress(const string& inputFile, const string& outputFile) {
    ifstream fin(inputFile);
    if (!fin) { cerr << "Error: Cannot open input file.\n"; return; }
 
    string text((istreambuf_iterator<char>(fin)), istreambuf_iterator<char>());
    fin.close();
 
    if (text.empty()) { cerr << "Error: File is empty.\n"; return; }
 
    auto freq  = buildFrequency(text);
    Node* root = buildTree(freq);
 
    unordered_map<char, string> codes;
    generateCodes(root, "", codes);
 
    // Build encoded bit string
    string bitString = "";
    for (char c : text) bitString += codes[c];
 
    // Pad to multiple of 8
    int padding = 8 - (bitString.size() % 8);
    if (padding != 8) bitString += string(padding, '0');
    else padding = 0;
 
    ofstream fout(outputFile, ios::binary);
    // Write padding info
    fout.put((char)padding);
    // Write frequency table size
    int tableSize = freq.size();
    fout.write((char*)&tableSize, sizeof(int));
    // Write frequency table
    for (auto& p : freq) {
        fout.put(p.first);
        fout.write((char*)&p.second, sizeof(int));
    }
    // Write compressed bytes
    for (size_t i = 0; i < bitString.size(); i += 8) {
        bitset<8> byte(bitString.substr(i, 8));
        fout.put((char)byte.to_ulong());
    }
    fout.close();
 
    cout << "Compressed successfully!\n";
    cout << "Original size : " << text.size()     << " bytes\n";
    cout << "Output file   : " << outputFile       << "\n";
}
 
// ─── Decompress ──────────────────────────────────────────────────────────────
void decompress(const string& inputFile, const string& outputFile) {
    ifstream fin(inputFile, ios::binary);
    if (!fin) { cerr << "Error: Cannot open compressed file.\n"; return; }
 
    int padding = (unsigned char)fin.get();
    int tableSize;
    fin.read((char*)&tableSize, sizeof(int));
 
    unordered_map<char, int> freq;
    for (int i = 0; i < tableSize; i++) {
        char c = fin.get();
        int f;
        fin.read((char*)&f, sizeof(int));
        freq[c] = f;
    }
 
    Node* root = buildTree(freq);
 
    string bitString = "";
    char byte;
    while (fin.get(byte)) {
        bitset<8> bits((unsigned char)byte);
        bitString += bits.to_string();
    }
    fin.close();
 
    // Remove padding
    bitString = bitString.substr(0, bitString.size() - padding);
 
    // Decode
    string result = "";
    Node* curr = root;
    for (char bit : bitString) {
        curr = (bit == '0') ? curr->left : curr->right;
        if (!curr->left && !curr->right) {
            result += curr->ch;
            curr = root;
        }
    }
 
    ofstream fout(outputFile);
    fout << result;
    fout.close();
    cout << "Decompressed successfully! Output: " << outputFile << "\n";
}
 
// ─── Main ────────────────────────────────────────────────────────────────────
int main() {
    int choice;
    cout << "==============================\n";
    cout << "   File Compression Tool\n";
    cout << "   Using Huffman Encoding\n";
    cout << "==============================\n";
    cout << "1. Compress a file\n";
    cout << "2. Decompress a file\n";
    cout << "Enter choice: ";
    cin >> choice;
 
    string input, output;
    if (choice == 1) {
        cout << "Enter input file name  : "; cin >> input;
        cout << "Enter output file name : "; cin >> output;
        compress(input, output);
    } else if (choice == 2) {
        cout << "Enter compressed file  : "; cin >> input;
        cout << "Enter output file name : "; cin >> output;
        decompress(input, output);
    } else {
        cout << "Invalid choice.\n";
    }
    return 0;
}
