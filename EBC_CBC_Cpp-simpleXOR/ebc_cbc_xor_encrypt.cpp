#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <string>
#include <random>   // for random_device, mt19937, uniform_int_distribution

using Byte = unsigned char;
using Block = std::vector<Byte>;

// generate random block of given size
Block randomBlock(size_t blockSize) {
    Block b(blockSize);
    std::random_device rd;   // hardware entropy (non-deterministic if available)
    std::mt19937 gen(rd());  // Mersenne Twister PRNG
    std::uniform_int_distribution<int> dist(0, 255);

    for (size_t i = 0; i < blockSize; i++) {
        b[i] = static_cast<Byte>(dist(gen));
    }
    return b;
}

// XOR dua blok
Block xorBlock(const Block &a, const Block &b) {
    Block res(a.size());
    for (size_t i = 0; i < a.size(); i++)
        res[i] = a[i] ^ b[i];
    return res;
}

// Bagi plaintext ke blok
std::vector<Block> toBlocks(const std::string &data, size_t blockSize) {
    std::vector<Block> blocks;
    for (size_t i = 0; i < data.size(); i += blockSize) {
        Block b(blockSize, 0);
        for (size_t j = 0; j < blockSize && i + j < data.size(); j++)
            b[j] = (Byte)data[i + j];
        blocks.push_back(b);
    }
    return blocks;
}

// ECB encryption
std::vector<Block> xorECB(const std::vector<Block> &blocks, const Block &key) {
    std::vector<Block> cipher;
    for (auto &b : blocks)
        cipher.push_back(xorBlock(b, key));
    return cipher;
}

// CBC encryption
std::vector<Block> xorCBC(const std::vector<Block> &blocks, const Block &key, const Block &iv) {
    std::vector<Block> cipher;
    Block prev = iv;
    for (auto &b : blocks) {
        Block tmp = xorBlock(b, prev);
        Block enc = xorBlock(tmp, key);
        cipher.push_back(enc);
        prev = enc;
    }
    return cipher;
}

// Simpan cipher ke file (hex)
void saveCipher(const std::vector<Block> &cipher, const std::string &filename) {
    std::ofstream fout(filename);
    if (!fout) {
        std::cerr << "Error: cannot open file " << filename << "\n";
        return;
    }
    for (auto &b : cipher) {
        for (Byte x : b) {
            fout << std::hex << std::setw(2) << std::setfill('0') << (int)x;
        }
    }
    fout << std::endl;
    fout.close();
}

// Simpan block (key/iv) ke file hex
void saveBlock(const Block &b, const std::string &filename) {
    std::ofstream fout(filename);
    for (Byte x : b) {
        fout << std::hex << std::setw(2) << std::setfill('0') << (int)x;
    }
    fout << std::endl;
    fout.close();
}

int main() {
    std::string inputFile = "plaintext.txt";   // file plaintext
    std::string outputECB = "cipher_ecb.txt";
    std::string outputCBC = "cipher_cbc.txt";

    // Baca plaintext dari file
    std::ifstream fin(inputFile);
    if (!fin) {
        std::cerr << "Error: cannot open " << inputFile << "\n";
        return 1;
    }
    std::string plaintext((std::istreambuf_iterator<char>(fin)), std::istreambuf_iterator<char>());
    fin.close();

    size_t blockSize = 8;

    // generate random key and iv
    Block key = randomBlock(blockSize);
    Block iv  = randomBlock(blockSize);

    auto blocks = toBlocks(plaintext, blockSize);

    auto cipherECB = xorECB(blocks, key);
    saveCipher(cipherECB, outputECB);

    auto cipherCBC = xorCBC(blocks, key, iv);
    saveCipher(cipherCBC, outputCBC);

    // Save key and IV so we can decrypt later
    saveBlock(key, "key.txt");
    saveBlock(iv, "iv.txt");

    std::cout << "Encryption done!\n";
    std::cout << "ECB -> " << outputECB << "\n";
    std::cout << "CBC -> " << outputCBC << "\n";
    std::cout << "Key saved to key.txt\n";
    std::cout << "IV saved to iv.txt\n";

    return 0;
}
