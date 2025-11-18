#include <QDebug>
#include <QSharedMemory>
#include <QCoreApplication>

int main(int argc, char *argv[])
{
    // Initializes the Qt core application (required for event loop support)
    QCoreApplication app(argc, argv);

    // Creates a QSharedMemory object that refers to the shared memory
    // segment identified by the key "shared-memory"
    QSharedMemory sharedMemory("shared-memory");

    // Attempts to attach to an existing shared memory segment
    // If the segment does not exist yet, attachment will fail
    if (!sharedMemory.attach())
    {
        qDebug() << "Failed to attach shared memory segment.";
        return -1;  // Exit if unable to attach
    }

    // Locks the memory block to safely read its contents without race conditions
    sharedMemory.lock();

    // Gets a pointer to the raw data stored in shared memory
    // The data is expected to be a null-terminated string
    const char* data = static_cast<const char*>(sharedMemory.data());

    // Reads only the actual string content (up to the null terminator)
    std::string buffer(data, strlen(data));

    // Unlocks the memory so other processes can access it again
    sharedMemory.unlock();

    // Prints the content read from the shared memory segment
    qDebug() << "APP2 Read Buffer: " << buffer;

    // Starts the Qt event loop to keep the application running
    return app.exec();
}
