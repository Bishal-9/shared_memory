#include <QDebug>
#include <QSharedMemory>
#include <QCoreApplication>

int main(int argc, char *argv[]) {
    // Initializes the Qt core application (required for event handling)
    QCoreApplication app(argc, argv);

    // Creates or attaches to a shared memory segment identifies by the keu "shared-memory"
    QSharedMemory sharedMemory("shared-memory");

    // Attempts to create a 1024-byte shared memory block
    // If it already exists, creation will fail
    if (!sharedMemory.create(1024))
    {
        qDebug() << "Failed to create shared memory segment.";
        return -1;  // Exit if the segment cannot be created
    }

    // The data that will be written into the shared memory
    std::string buffer("Hello from app1!");

    // Locks the shared memory segment to ensure exclusive write access
    sharedMemory.lock();

    // Clears the entire shared memory region (fills it with zeros)
    memset(sharedMemory.data(), 0, sharedMemory.size());

    // Copies the string (plus null terminator) into shared memory
    memcpy(sharedMemory.data(), buffer.data(), buffer.size() + 1);

    // Unlocks the shared memory segment so other processses can access it
    sharedMemory.unlock();

    // Prints buffer
    qDebug() << "APP1 Write Buffer: " << buffer;

    // Starts the Qt event loop (required for keeping the app alive)
    return app.exec();
}