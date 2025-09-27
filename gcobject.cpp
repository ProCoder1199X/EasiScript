/**
 * @file gcobject.cpp
 * @brief Example implementation of a simple garbage collector and GCObject for EasiScript.
 * @copyright 2025 PulsewaveSoftware
 * @license MIT
 * @section usage Usage
 *   Demonstrates a simple garbage collection mechanism for educational purposes.
 */
#include <iostream>
#include <unordered_set>

class GCObject {
public:
    virtual ~GCObject() = default;
    virtual bool isReachable() const = 0; // Pure virtual function to check reachability
};

class GarbageCollector {
private:
    static std::unordered_set<GCObject*> objects;

public:
    static void registerObject(GCObject* obj) {
        objects.insert(obj);
    }

    static void unregisterObject(GCObject* obj) {
        objects.erase(obj);
    }

    static void collectGarbage() {
        for (auto it = objects.begin(); it != objects.end(); ) {
            if (!(*it)->isReachable()) {
                delete *it; // Delete unreachable objects
                it = objects.erase(it); // Remove from the set
            } else {
                ++it; // Move to the next object
            }
        }
    }
};

std::unordered_set<GCObject*> GarbageCollector::objects;

// Example of an object that inherits from GCObject
class ExampleObject : public GCObject {
private:
    ExampleObject* dependentObject; // A reference to another ExampleObject

public:
    ExampleObject() {
        GarbageCollector::registerObject(this);
        dependentObject = nullptr; // Initialize with no dependencies
    }

    ~ExampleObject() {
        GarbageCollector::unregisterObject(this);
        std::cout << "ExampleObject destroyed." << std::endl;
    }

    void setDependent(ExampleObject* obj) {
        dependentObject = obj;
    }

    bool isReachable() const override {
        // An object is reachable if it has a dependency that is also reachable
        return dependentObject != nullptr; // You can add more logic to check the dependency chain
    }
};

// Example usage
int main() {
    // Create some objects
    ExampleObject* obj1 = new ExampleObject();
    ExampleObject* obj2 = new ExampleObject();

    // Set obj1 as a dependent of obj2
    obj2->setDependent(obj1);

    // Collect garbage (this will not delete obj2 since it has a dependency)
    GarbageCollector::collectGarbage();

    // Clear the reference to obj1 from obj2
    obj2->setDependent(nullptr);

    // Collect garbage again (this time obj1 will be deleted)
    GarbageCollector::collectGarbage();

    return 0;
}
