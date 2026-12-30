#ifndef CAMPUS_GRAPH_H
#define CAMPUS_GRAPH_H

#include<string>

using namespace std;

class GraphVertex;

class GraphEdge
{
private:
    GraphVertex* destination;
    GraphEdge* next;

public:
    GraphEdge(GraphVertex* destination);

    GraphVertex* getDestination() const;
    GraphEdge* getNext() const;
    void setNext(GraphEdge* next);
};

class GraphVertex
{
private:
    string locationId;
    string locationName;
    GraphEdge* firstEdge;
    GraphEdge* lastEdge;
    GraphVertex* next;
    bool visited;
    GraphVertex* previous;

public:
    GraphVertex(const string& locationId, const string& locationName);
    ~GraphVertex();

    GraphVertex(const GraphVertex&) = delete;
    GraphVertex& operator=(const GraphVertex&) = delete;

    string getLocationId() const;
    string getLocationName() const;
    GraphEdge* getFirstEdge() const;
    GraphVertex* getNext() const;
    bool getVisited() const;
    GraphVertex* getPrevious() const;

    void setNext(GraphVertex* next);
    void setVisited(bool visited);
    void setPrevious(GraphVertex* previous);
    bool hasConnection(GraphVertex* destination) const;
    void addEdge(GraphVertex* destination);
};

class GraphConnectionNode
{
private:
    GraphVertex* firstLocation;
    GraphVertex* secondLocation;
    GraphConnectionNode* next;

public:
    GraphConnectionNode(GraphVertex* firstLocation,
        GraphVertex* secondLocation);

    GraphVertex* getFirstLocation() const;
    GraphVertex* getSecondLocation() const;
    GraphConnectionNode* getNext() const;
    void setNext(GraphConnectionNode* next);
};

class CampusGraph
{
private:
    GraphVertex* first;
    GraphVertex* last;
    int size;
    GraphConnectionNode* firstConnection;
    GraphConnectionNode* lastConnection;
    int connectionSize;

    void resetTraversal();
    string buildRoute(GraphVertex* destination) const;

public:
    CampusGraph();
    ~CampusGraph();

    CampusGraph(const CampusGraph&) = delete;
    CampusGraph& operator=(const CampusGraph&) = delete;

    bool addLocation(const string& locationId, const string& locationName);
    GraphVertex* findLocation(const string& locationId) const;
    bool addConnection(const string& firstLocationId,
        const string& secondLocationId);
    string findRoute(const string& startLocationId,
        const string& destinationLocationId);
    GraphVertex* getFirst() const;
    GraphConnectionNode* getFirstConnection() const;
    bool isEmpty() const;
    int getSize() const;
    int getConnectionSize() const;
    void clear();
    void display() const;
};

// Function definitions
#include<iostream>

using namespace std;

class VertexQueueNode
{
private:
    GraphVertex* data;
    VertexQueueNode* next;

public:
    VertexQueueNode(GraphVertex* data)
    {
        this->data = data;
        next = nullptr;
    }

    GraphVertex* getData() const
    {
        return data;
    }

    VertexQueueNode* getNext() const
    {
        return next;
    }

    void setNext(VertexQueueNode* next)
    {
        this->next = next;
    }
};

class VertexQueue
{
private:
    VertexQueueNode* front;
    VertexQueueNode* rear;

public:
    VertexQueue()
    {
        front = nullptr;
        rear = nullptr;
    }

    ~VertexQueue()
    {
        clear();
    }

    VertexQueue(const VertexQueue&) = delete;
    VertexQueue& operator=(const VertexQueue&) = delete;

    bool isEmpty() const
    {
        return front == nullptr;
    }

    void enqueue(GraphVertex* vertex)
    {
        VertexQueueNode* newNode = new VertexQueueNode(vertex);

        if (isEmpty())
        {
            front = newNode;
            rear = newNode;
        }
        else
        {
            rear->setNext(newNode);
            rear = newNode;
        }
    }

    GraphVertex* dequeue()
    {
        if (isEmpty())
        {
            return nullptr;
        }

        VertexQueueNode* nodeToDelete = front;
        GraphVertex* vertex = front->getData();
        front = front->getNext();
        delete nodeToDelete;

        if (front == nullptr)
        {
            rear = nullptr;
        }

        return vertex;
    }

    void clear()
    {
        while (!isEmpty())
        {
            dequeue();
        }

        rear = nullptr;
    }
};

GraphEdge::GraphEdge(GraphVertex* destination)
{
    this->destination = destination;
    next = nullptr;
}

GraphVertex* GraphEdge::getDestination() const
{
    return destination;
}

GraphEdge* GraphEdge::getNext() const
{
    return next;
}

void GraphEdge::setNext(GraphEdge* next)
{
    this->next = next;
}

GraphVertex::GraphVertex(const string& locationId,
    const string& locationName)
{
    this->locationId = locationId;
    this->locationName = locationName;
    firstEdge = nullptr;
    lastEdge = nullptr;
    next = nullptr;
    visited = false;
    previous = nullptr;
}

GraphVertex::~GraphVertex()
{
    GraphEdge* current = firstEdge;

    while (current != nullptr)
    {
        GraphEdge* edgeToDelete = current;
        current = current->getNext();
        delete edgeToDelete;
    }

    firstEdge = nullptr;
    lastEdge = nullptr;
}

string GraphVertex::getLocationId() const
{
    return locationId;
}

string GraphVertex::getLocationName() const
{
    return locationName;
}

GraphEdge* GraphVertex::getFirstEdge() const
{
    return firstEdge;
}

GraphVertex* GraphVertex::getNext() const
{
    return next;
}

bool GraphVertex::getVisited() const
{
    return visited;
}

GraphVertex* GraphVertex::getPrevious() const
{
    return previous;
}

void GraphVertex::setNext(GraphVertex* next)
{
    this->next = next;
}

void GraphVertex::setVisited(bool visited)
{
    this->visited = visited;
}

void GraphVertex::setPrevious(GraphVertex* previous)
{
    this->previous = previous;
}

bool GraphVertex::hasConnection(GraphVertex* destination) const
{
    GraphEdge* current = firstEdge;

    while (current != nullptr)
    {
        if (current->getDestination() == destination)
        {
            return true;
        }

        current = current->getNext();
    }

    return false;
}

void GraphVertex::addEdge(GraphVertex* destination)
{
    GraphEdge* newEdge = new GraphEdge(destination);

    if (firstEdge == nullptr)
    {
        firstEdge = newEdge;
        lastEdge = newEdge;
    }
    else
    {
        lastEdge->setNext(newEdge);
        lastEdge = newEdge;
    }
}

GraphConnectionNode::GraphConnectionNode(GraphVertex* firstLocation,
    GraphVertex* secondLocation)
{
    this->firstLocation = firstLocation;
    this->secondLocation = secondLocation;
    next = nullptr;
}

GraphVertex* GraphConnectionNode::getFirstLocation() const
{
    return firstLocation;
}

GraphVertex* GraphConnectionNode::getSecondLocation() const
{
    return secondLocation;
}

GraphConnectionNode* GraphConnectionNode::getNext() const
{
    return next;
}

void GraphConnectionNode::setNext(GraphConnectionNode* next)
{
    this->next = next;
}

CampusGraph::CampusGraph()
{
    first = nullptr;
    last = nullptr;
    size = 0;
    firstConnection = nullptr;
    lastConnection = nullptr;
    connectionSize = 0;
}

CampusGraph::~CampusGraph()
{
    clear();
}

bool CampusGraph::addLocation(const string& locationId,
    const string& locationName)
{
    if (locationId == "" || findLocation(locationId) != nullptr)
    {
        return false;
    }

    GraphVertex* newVertex = new GraphVertex(locationId, locationName);

    if (isEmpty())
    {
        first = newVertex;
        last = newVertex;
    }
    else
    {
        last->setNext(newVertex);
        last = newVertex;
    }

    size++;
    return true;
}

GraphVertex* CampusGraph::findLocation(const string& locationId) const
{
    GraphVertex* current = first;

    while (current != nullptr)
    {
        if (current->getLocationId() == locationId)
        {
            return current;
        }

        current = current->getNext();
    }

    return nullptr;
}

bool CampusGraph::addConnection(const string& firstLocationId,
    const string& secondLocationId)
{
    GraphVertex* firstVertex = findLocation(firstLocationId);
    GraphVertex* secondVertex = findLocation(secondLocationId);

    if (firstVertex == nullptr || secondVertex == nullptr ||
        firstVertex == secondVertex)
    {
        return false;
    }

    if (firstVertex->hasConnection(secondVertex) ||
        secondVertex->hasConnection(firstVertex))
    {
        return false;
    }

    firstVertex->addEdge(secondVertex);
    secondVertex->addEdge(firstVertex);

    GraphConnectionNode* newConnection = new GraphConnectionNode(
        firstVertex, secondVertex);

    if (firstConnection == nullptr)
    {
        firstConnection = newConnection;
        lastConnection = newConnection;
    }
    else
    {
        lastConnection->setNext(newConnection);
        lastConnection = newConnection;
    }

    connectionSize++;
    return true;
}

void CampusGraph::resetTraversal()
{
    GraphVertex* current = first;

    while (current != nullptr)
    {
        current->setVisited(false);
        current->setPrevious(nullptr);
        current = current->getNext();
    }
}

string CampusGraph::buildRoute(GraphVertex* destination) const
{
    if (destination->getPrevious() == nullptr)
    {
        return destination->getLocationId();
    }

    return buildRoute(destination->getPrevious()) + " -> " +
        destination->getLocationId();
}

string CampusGraph::findRoute(const string& startLocationId,
    const string& destinationLocationId)
{
    GraphVertex* start = findLocation(startLocationId);
    GraphVertex* destination = findLocation(destinationLocationId);

    if (start == nullptr || destination == nullptr)
    {
        return "";
    }

    resetTraversal();
    VertexQueue queue;
    start->setVisited(true);
    queue.enqueue(start);

    while (!queue.isEmpty())
    {
        GraphVertex* current = queue.dequeue();

        if (current == destination)
        {
            string route = buildRoute(destination);
            resetTraversal();
            return route;
        }

        GraphEdge* edge = current->getFirstEdge();

        while (edge != nullptr)
        {
            GraphVertex* adjacent = edge->getDestination();

            if (!adjacent->getVisited())
            {
                adjacent->setVisited(true);
                adjacent->setPrevious(current);
                queue.enqueue(adjacent);
            }

            edge = edge->getNext();
        }
    }

    resetTraversal();
    return "";
}

GraphVertex* CampusGraph::getFirst() const
{
    return first;
}

GraphConnectionNode* CampusGraph::getFirstConnection() const
{
    return firstConnection;
}

bool CampusGraph::isEmpty() const
{
    return first == nullptr;
}

int CampusGraph::getSize() const
{
    return size;
}

int CampusGraph::getConnectionSize() const
{
    return connectionSize;
}

void CampusGraph::clear()
{
    GraphConnectionNode* connection = firstConnection;

    while (connection != nullptr)
    {
        GraphConnectionNode* connectionToDelete = connection;
        connection = connection->getNext();
        delete connectionToDelete;
    }

    firstConnection = nullptr;
    lastConnection = nullptr;
    connectionSize = 0;

    GraphVertex* current = first;

    while (current != nullptr)
    {
        GraphVertex* vertexToDelete = current;
        current = current->getNext();
        delete vertexToDelete;
    }

    first = nullptr;
    last = nullptr;
    size = 0;
}

void CampusGraph::display() const
{
    if (isEmpty())
    {
        cout << "Campus graph is empty." << endl;
        return;
    }

    GraphVertex* current = first;

    while (current != nullptr)
    {
        cout << current->getLocationId() << " ("
            << current->getLocationName() << "): ";

        GraphEdge* edge = current->getFirstEdge();

        if (edge == nullptr)
        {
            cout << "No connections";
        }

        while (edge != nullptr)
        {
            cout << edge->getDestination()->getLocationId();
            edge = edge->getNext();

            if (edge != nullptr)
            {
                cout << " -> ";
            }
        }

        cout << endl;
        current = current->getNext();
    }
}

#endif
