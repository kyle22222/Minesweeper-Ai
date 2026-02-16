#ifndef GRAPH_H
#define GRAPH_H

#include <QList>
#include <QQueue>

template<class T>
class Graph {
    public:
        using Vertex = T;
        Graph() = default;
        QHash<Vertex, QList<Vertex>> vertexList;

        void addVertex(Vertex v) {
            if (!v) return;

            if (!vertexList.contains(v)) vertexList.insert(v, {});
        }

        bool hasVertex(Vertex v) const {
            return vertexList.contains(v);
        }

        void addUndirectedEdge(Vertex a, Vertex b) {
            if (!a || !b || a == b) return;

            addVertex(a);
            addVertex(b);
            auto& va = vertexList[a];
            auto& vb = vertexList[b];

            if (!containsPtr(va, b)) va.append(b);

            if (!containsPtr(vb, a)) vb.append(a);
        }

        const QList<Vertex>& neighbours(Vertex v) const {
            static const QList<Vertex> kEmpty;
            auto it = vertexList.constFind(v);
            return (it == vertexList.constEnd()) ? kEmpty : it.value();
        }

        int degree(Vertex v) const {
            return neighbours(v).size();
        }

        int vertexCount() const {
            return vertexList.size();
        }

        QList<Vertex> vertices() const {
            return vertexList.keys().toVector();
        }

        template <typename Visit, typename Condition>
        void bfs(Vertex start, Visit visit, Condition con) const {
            if (!start || !hasVertex(start)) return;

            QSet<Vertex> seen;
            QQueue<Vertex> q;
            seen.insert(start);
            q.enqueue(start);

            while (!q.isEmpty()) {
                Vertex v = q.dequeue();
                visit(v);

                for (Vertex u : neighbours(v)) {
                    if (u && !seen.contains(u)) {
                        seen.insert(u);

                        if (con(u)) q.enqueue(u);
                        else visit(u);
                    }
                }
            }
        }

    private:
        //QHash<Vertex, QList<Vertex>> vertexList;

        static bool containsPtr(const QList<Vertex>& vec, Vertex x) {
            for (Vertex v : vec) if (v == x) return true;

            return false;
        }
};

#endif // GRAPH_H
