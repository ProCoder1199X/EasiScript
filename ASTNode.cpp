/**
 * @file ASTNode.cpp
 * @brief Implementation of AST node types for EasiScript.
 * @copyright 2025 PulsewaveSoftware
 * @license MIT
 * @section usage Usage
 *   Implements the various AST node types for EasiScript.
 */
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <thread>
#include <mutex>
#include <algorithm>
#include <ctime>
#include <stdexcept>
#include <cctype>
#include <cmath>

// Base class for AST nodes
class ASTNode {
public:
    virtual void interpretCommand() = 0;
};

// Example implementations of AST nodes for various commands

// Node for PRINT command
class PrintNode : public ASTNode {
public:
    std::string message;
    void interpretCommand() override {
        std::cout << message << std::endl;
    }
};

// Node for ADD command
class AddNode : public ASTNode {
public:
    double a, b;
    void interpretCommand() override {
        std::cout << "Result: " << (a + b) << std::endl;
    }
};

// Node for SUBTRACT command
class SubtractNode : public ASTNode {
public:
    double a, b;
    void interpretCommand() override {
        std::cout << "Result: " << (a - b) << std::endl;
    }
};

// Node for MULTIPLY command
class MultiplyNode : public ASTNode {
public:
    double a, b;
    void interpretCommand() override {
        std::cout << "Result: " << (a * b) << std::endl;
    }
};

// Node for DIVIDE command
class DivideNode : public ASTNode {
public:
    double a, b;
    void interpretCommand() override {
        if (b != 0) {
            std::cout << "Result: " << (a / b) << std::endl;
        } else {
            std::cerr << "Error: Division by zero." << std::endl;
        }
    }
};

// Node for MOD command
class ModNode : public ASTNode {
public:
    int a, b;
    void interpretCommand() override {
        if (b != 0) {
            std::cout << "Result: " << (a % b) << std::endl;
        } else {
            std::cerr << "Error: Division by zero." << std::endl;
        }
    }
};

// Node for INCREMENT command
class IncrementNode : public ASTNode {
public:
    double& variable;
    void interpretCommand() override {
        variable++;
        std::cout << "Incremented: " << variable << std::endl;
    }
};

// Node for DECREMENT command
class DecrementNode : public ASTNode {
public:
    double& variable;
    void interpretCommand() override {
        variable--;
        std::cout << "Decremented: " << variable << std::endl;
    }
};

// Node for CONCAT command
class ConcatNode : public ASTNode {
public:
    std::string str1, str2;
    void interpretCommand() override {
        std::cout << "Concatenated: " << str1 + str2 << std::endl;
    }
};

// Node for SPLIT command
class SplitNode : public ASTNode {
public:
    std::string data;
    char delimiter;
    void interpretCommand() override {
        std::vector<std::string> result = splitString(data, delimiter);
        std::cout << "Split result: ";
        for (const auto& str : result) {
            std::cout << str << " ";
        }
        std::cout << std::endl;
    }

    std::vector<std::string> splitString(const std::string& str, char delimiter) {
        std::vector<std::string> tokens;
        std::string token;
        std::istringstream tokenStream(str);
        while (std::getline(tokenStream, token, delimiter)) {
            tokens.push_back(token);
        }
        return tokens;
    }
};

// Node for REPLACE command
class ReplaceNode : public ASTNode {
public:
    std::string data, oldStr, newStr;
    void interpretCommand() override {
        std::string result = data;
        size_t pos = 0;
        while ((pos = result.find(oldStr, pos)) != std::string::npos) {
            result.replace(pos, oldStr.length(), newStr);
            pos += newStr.length();
        }
        std::cout << "Replaced string: " << result << std::endl;
    }
};

// Node for UPPER command
class UpperNode : public ASTNode {
public:
    std::string data;
    void interpretCommand() override {
        std::string result = data;
        std::transform(result.begin(), result.end(), result.begin(), ::toupper);
        std::cout << "Upper case: " << result << std::endl;
    }
};

// Node for LOWER command
class LowerNode : public ASTNode {
public:
    std::string data;
    void interpretCommand() override {
        std::string result = data;
        std::transform(result.begin(), result.end(), result.begin(), ::tolower);
        std::cout << "Lower case: " << result << std::endl;
    }
};

// Node for STRIP command
class StripNode : public ASTNode {
public:
    std::string data;
    void interpretCommand() override {
        std::string result = data;
        result.erase(result.begin(), std::find_if(result.begin(), result.end(), [](unsigned char ch) {
            return !std::isspace(ch);
        }));
        result.erase(std::find_if(result.rbegin(), result.rend(), [](unsigned char ch) {
            return !std::isspace(ch);
        }).base(), result.end());
        std::cout << "Stripped string: " << result << std::endl;
    }
};

// Node for STARTSWITH command
class StartsWithNode : public ASTNode {
public:
    std::string data, prefix;
    void interpretCommand() override {
        bool result = data.rfind(prefix, 0) == 0;
        std::cout << "Starts with " << prefix << ": " << result << std::endl;
    }
};

// Node for ENDSWITH command
class EndsWithNode : public ASTNode {
public:
    std::string data, suffix;
    void interpretCommand() override {
        bool result = data.size() >= suffix.size() && data.compare(data.size() - suffix.size(), suffix.size(), suffix) == 0;
        std::cout << "Ends with " << suffix << ": " << result << std::endl;
    }
};

// Node for NOW command
class NowNode : public ASTNode {
public:
    void interpretCommand() override {
        std::time_t now = std::time(0);
        std::cout << "Current time: " << std::ctime(&now);
    }
};

// Node for SLEEP command
class SleepNode : public ASTNode {
public:
    int seconds;
    void interpretCommand() override {
        std::this_thread::sleep_for(std::chrono::seconds(seconds));
        std::cout << "Slept for " << seconds << " seconds." << std::endl;
    }
};

// Node for OPEN command
class OpenNode : public ASTNode {
public:
    std::string filename;
    std::ifstream fileStream;
    void interpretCommand() override {
        fileStream.open(filename);
        if (fileStream.is_open()) {
            std::cout << "Opened file: " << filename << std::endl;
        } else {
            std::cerr << "Error opening file: " << filename << std::endl;
        }
    }
};

// Node for READ command
class ReadNode : public ASTNode {
public:
    std::ifstream& fileStream;
    void interpretCommand() override {
        std::string line;
        if (std::getline(fileStream, line)) {
            std::cout << "Read line: " << line << std::endl;
        } else {
            std::cerr << "Error reading line from file." << std::endl;
        }
    }
};

// Node for WRITE command
class WriteNode : public ASTNode {
public:
    std::string data;
    std::ofstream& fileStream;
    void interpretCommand() override {
        fileStream << data << std::endl;
        std::cout << "Wrote line: " << data << " to file." << std::endl;
    }
};

// Node for CLOSE command
class CloseNode : public ASTNode {
public:
    std::ifstream& fileStream;
    void interpretCommand() override {
        if (fileStream.is_open()) {
            fileStream.close();
            std::cout << "Closed file." << std::endl;
        } else {
            std::cerr << "File is not open." << std::endl;
        }
    }
};

// Node for DELETE command
class DeleteNode : public ASTNode {
public:
    std::string filename;
    void interpretCommand() override {
        if (std::remove(filename.c_str()) != 0) {
            std::cerr << "Error deleting file: " << filename << std::endl;
        } else {
            std::cout << "Deleted file: " << filename << std::endl;
        }
    }
};

// Node for RENAME command
class RenameNode : public ASTNode {
public:
    std::string oldName, newName;
    void interpretCommand() override {
        if (std::rename(oldName.c_str(), newName.c_str()) != 0) {
            std::cerr << "Error renaming file: " << oldName << std::endl;
        } else {
            std::cout << "Renamed file from " << oldName << " to " << newName << std::endl;
        }
    }
};

// Node for EXISTS command
class ExistsNode : public ASTNode {
public:
    std::string filename;
    void interpretCommand() override {
        std::ifstream file(filename);
        std::cout << "File " << filename << (file.good() ? " exists." : " does not exist.") << std::endl;
    }
};

// Node for TRY command
class TryNode : public ASTNode {
public:
    ASTNode* tryBlock;
    ASTNode* exceptBlock;
    void interpretCommand() override {
        try {
            tryBlock->interpretCommand();
        } catch (const std::exception& e) {
            std::cerr << "Exception caught: " << e.what() << std::endl;
            if (exceptBlock) {
                exceptBlock->interpretCommand();
            }
        }
    }
};

// Node for EXCEPT command
class ExceptNode : public ASTNode {
public:
    void interpretCommand() override {
        std::cout << "Handling exception..." << std::endl;
    }
};

// Node for RAISE command
class RaiseNode : public ASTNode {
public:
    void interpretCommand() override {
        throw std::runtime_error("Explicit exception raised.");
    }
};

// Node for ASSERT command
class AssertNode : public ASTNode {
public:
    bool condition;
    void interpretCommand() override {
        if (!condition) {
            std::cerr << "Assertion failed!" << std::endl;
        } else {
            std::cout << "Assertion passed." << std::endl;
        }
    }
};

// Node for SQRT command
class SqrtNode : public ASTNode {
public:
    double value;
    void interpretCommand() override {
        if (value < 0) {
            std::cerr << "Error: Negative value." << std::endl;
        } else {
            std::cout << "Square root: " << std::sqrt(value) << std::endl;
        }
    }
};

// Node for POW command
class PowNode : public ASTNode {
public:
    double base, exponent;
    void interpretCommand() override {
        std::cout << "Power: " << std::pow(base, exponent) << std::endl;
    }
};

// Node for ABS command
class AbsNode : public ASTNode {
public:
    double value;
    void interpretCommand() override {
        std::cout << "Absolute value: " << std::abs(value) << std::endl;
    }
};

// Node for MIN command
class MinNode : public ASTNode {
public:
    double a, b;
    void interpretCommand() override {
        std::cout << "Minimum: " << std::min(a, b) << std::endl;
    }
};

// Node for MAX command
class MaxNode : public ASTNode {
public:
    double a, b;
    void interpretCommand() override {
        std::cout << "Maximum: " << std::max(a, b) << std::endl;
    }
};

// Node for ROUND command
class RoundNode : public ASTNode {
public:
    double value;
    void interpretCommand() override {
        std::cout << "Rounded value: " << std::round(value) << std::endl;
    }
};

// Node for CEIL command
class CeilNode : public ASTNode {
public:
    double value;
    void interpretCommand() override {
        std::cout << "Ceiling value: " << std::ceil(value) << std::endl;
    }
};

// Node for FLOOR command
class FloorNode : public ASTNode {
public:
    double value;
    void interpretCommand() override {
        std::cout << "Floor value: " << std::floor(value) << std::endl;
    }
};

// Node for RANDOM command
class RandomNode : public ASTNode {
public:
    int min, max;
    void interpretCommand() override {
        int randomValue = rand() % (max - min + 1) + min;
        std::cout << "Random value: " << randomValue << std::endl;
    }
};

// Node for CONNECT command
class ConnectNode : public ASTNode {
public:
    std::string address;
    void interpretCommand() override {
        std::cout << "Connecting to: " << address << std::endl;
        // Implement connection logic here
    }
};

// Node for DISCONNECT command
class DisconnectNode : public ASTNode {
public:
    void interpretCommand() override {
        std::cout << "Disconnecting..." << std::endl;
        // Implement disconnection logic here
    }
};

// Node for SEND command
class SendNode : public ASTNode {
public:
    std::string data;
    void interpretCommand() override {
        std::cout << "Sending data: " << data << std::endl;
        // Implement send logic here
    }
};

// Node for RECEIVE command
class ReceiveNode : public ASTNode {
public:
    void interpretCommand() override {
        std::cout << "Receiving data..." << std::endl;
        // Implement receive logic here
    }
};

// Node for PING command
class PingNode : public ASTNode {
public:
    std::string address;
    void interpretCommand() override {
        std::cout << "Pinging: " << address << std::endl;
        // Implement ping logic here
    }
};

// Node for THREAD command
class ThreadNode : public ASTNode {
public:
    void interpretCommand() override {
        std::cout << "Starting new thread..." << std::endl;
        // Implement threading logic here
    }
};

// Node for LOCK command
class LockNode : public ASTNode {
public:
    std::mutex& mtx;
    LockNode(std::mutex& mutex) : mtx(mutex) {} // Constructor to initialize the reference
    void interpretCommand() override {
        std::cout << "Locking mutex" << std::endl;
        mtx.lock();
    }
};


// Node for UNLOCK command
class UnlockNode : public ASTNode {
public:
    std::mutex& mtx;
    UnlockNode(std::mutex& mutex) : mtx(mutex) {} // Constructor to initialize the reference
    void interpretCommand() override {
        std::cout << "Unlocking mutex" << std::endl;
        mtx.unlock();
    }
};


// Node for SIGNAL command
class SignalNode : public ASTNode {
public:
    void interpretCommand() override {
        std::cout << "Signaling..." << std::endl;
        // Implement signaling logic here
    }
};

// Node for WAIT command
class WaitNode : public ASTNode {
public:
    void interpretCommand() override {
        std::cout << "Waiting..." << std::endl;
        // Implement wait logic here
    }
};

// Node for NOTIFY command
class NotifyNode : public ASTNode {
public:
    void interpretCommand() override {
        std::cout << "Notifying..." << std::endl;
        // Implement notify logic here
    }
};

// Node for DRAW command
class DrawNode : public ASTNode {
public:
    void interpretCommand() override {
        std::cout << "Drawing..." << std::endl;
        // Implement drawing logic here
    }
};

// Node for RENDER command
class RenderNode : public ASTNode {
public:
    void interpretCommand() override {
        std::cout << "Rendering..." << std::endl;
        // Implement rendering logic here
    }
};

// Node for UPDATE command
class UpdateNode : public ASTNode {
public:
    void interpretCommand() override {
        std::cout << "Updating..." << std::endl;
        // Implement update logic here
    }
};

// Node for CLEAR_SCREEN command
class ClearScreenNode : public ASTNode {
public:
    void interpretCommand() override {
        std::cout << "Clearing screen..." << std::endl;
        // Implement screen clearing logic here
    }
};

// Node for SET_COLOR command
class SetColorNode : public ASTNode {
public:
    int r, g, b;
    void interpretCommand() override {
        std::cout << "Setting color to (" << r << ", " << g << ", " << b << ")" << std::endl;
        // Implement color setting logic here
    }
};

// Node for SET_FONT command
class SetFontNode : public ASTNode {
public:
    std::string fontName;
    void interpretCommand() override {
        std::cout << "Setting font to: " << fontName << std::endl;
        // Implement font setting logic here
    }
};

// Node for SHOW_MESSAGE command
class ShowMessageNode : public ASTNode {
public:
    std::string message;
    void interpretCommand() override {
        std::cout << "Message: " << message << std::endl;
    }
};

// Node for HIDE_MESSAGE command
class HideMessageNode : public ASTNode {
public:
    void interpretCommand() override {
        std::cout << "Hiding message..." << std::endl;
        // Implement hide message logic here
    }
};

// Node for NOOP command
class NoopNode : public ASTNode {
public:
    void interpretCommand() override {
        // No operation
    }
};

// Node for ALIAS command
class AliasNode : public ASTNode {
public:
    std::string name, command;
    void interpretCommand() override {
        std::cout << "Alias " << name << " for command: " << command << std::endl;
        // Implement alias logic here
    }
};

// Node for DEFINE command
class DefineNode : public ASTNode {
public:
    std::string name, value;
    void interpretCommand() override {
        std::cout << "Defining " << name << " as " << value << std::endl;
        // Implement define logic here
    }
};

// Node for INCLUDE command
class IncludeNode : public ASTNode {
public:
    std::string filename;
    void interpretCommand() override {
        std::cout << "Including: " << filename << std::endl;
        // Implement include logic here
    }
};

// Node for REQUIRE command
class RequireNode : public ASTNode {
public:
    std::string filename;
    void interpretCommand() override {
        std::cout << "Requiring: " << filename << std::endl;
        // Implement require logic here
    }
};

// Node for IMPORT command
class ImportNode : public ASTNode {
public:
    std::string moduleName;
    void interpretCommand() override {
        std::cout << "Importing module: " << moduleName << std::endl;
        // Implement import logic here
    }
};

// Node for EXPORT command
class ExportNode : public ASTNode {
public:
    std::string moduleName;
    void interpretCommand() override {
        std::cout << "Exporting module: " << moduleName << std::endl;
        // Implement export logic here
    }
};

// Node for NAMESPACE command
class NamespaceNode : public ASTNode {
public:
    std::string name;
    void interpretCommand() override {
        std::cout << "Entering namespace: " << name << std::endl;
        // Implement namespace logic here
    }
};

// Main function to test the implementation
int main() {
    std::cout << "EasiScript Interpreter" << std::endl;
    

    
    

    return 0;
}
