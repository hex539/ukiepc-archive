import java.io.*;
import java.util.*;

public class journey_mb_objects {
    static final int INF = Integer.MAX_VALUE;

    static class TimeSpace implements Comparable<TimeSpace> {
        final int time, space;
        List<Edge> incoming;

        int marker = INF, unbannedMarker = INF;
        Edge bannedEdge = null;

        TimeSpace(int time, int space) {
            this.time = time;
            this.space = space;
        }
        public int compareTo(TimeSpace that) {
            return Integer.compare(time, that.time);
        }
        public int hashCode() {
            return 31 * time + space;
        }
        public boolean equals(Object o) {
            TimeSpace that = (TimeSpace) o;
            return time == that.time && space == that.space;
        }
        void createLists() {
            incoming = new ArrayList<>(2);
        }
        void relaxBackwards() {
            if (marker != INF) {
                for (Edge e : incoming) {
                    TimeSpace src = e.src;
                    src.marker = Math.min(src.marker, marker);
                    if (src.bannedEdge != e) {
                        src.unbannedMarker = Math.min(src.unbannedMarker, marker);
                    }
                }
            }
        }
    }

    static class Edge {
        final TimeSpace src, dst;
        Edge(TimeSpace src, TimeSpace dst) {
            this.src = src;
            this.dst = dst;
        }
    }

    static class Context {
        final Map<TimeSpace, TimeSpace> timeSpaces = new HashMap<>();
        final Map<String, Integer> airportIndices = new HashMap<>();
        TimeSpace[] sortedTimeSpaces;

        TimeSpace resolveTS(int time, int space) {
            TimeSpace ts = new TimeSpace(time, space);
            TimeSpace tv = timeSpaces.get(ts);
            if (tv != null) return tv;
            ts.createLists();
            timeSpaces.put(ts, ts);
            return ts;
        }

        int resolveAirport(String name) {
            Integer rv = airportIndices.get(name);
            if (rv != null) return rv;
            int size = airportIndices.size();
            airportIndices.put(name, size);
            return size;
        }

        TimeSpace[] allTimeSpaces() {
            if (sortedTimeSpaces == null) {
                sortedTimeSpaces = timeSpaces.keySet().toArray(new TimeSpace[timeSpaces.size()]);
                Arrays.sort(sortedTimeSpaces);
            }
            return sortedTimeSpaces;
        }

        void linkAirports(int spaceToMark) {
            TimeSpace[] all = allTimeSpaces();
            TimeSpace[] prev = new TimeSpace[airportIndices.size()];
            for (TimeSpace ts : all) {
                if (ts.space == spaceToMark) {
                    ts.marker = ts.time;
                }
                TimeSpace p = prev[ts.space];
                if (p != null) {
                    ts.incoming.add(new Edge(p, ts));
                }
                prev[ts.space] = ts;
            }
        }
    }

    private static int parseTime(String time) {
        int di = time.indexOf('d');
        int d = Integer.parseInt(time.substring(0, di));
        int h = 10 * time.charAt(di + 1) + time.charAt(di + 2) - 11 * '0';
        int m = 10 * time.charAt(di + 4) + time.charAt(di + 5) - 11 * '0';
        return (d * 24 + h) * 60 + m;
    }

    private static Edge parseEdge(String line, Context ctx) {
        StringTokenizer st = new StringTokenizer(line);
        int src = ctx.resolveAirport(st.nextToken());
        int srcT = parseTime(st.nextToken());
        int dst = ctx.resolveAirport(st.nextToken());
        int dstT = parseTime(st.nextToken());
        return new Edge(ctx.resolveTS(srcT, src), ctx.resolveTS(dstT, dst));
    }

    private static void readEdgesIn(Edge[] edges, BufferedReader in, Context ctx) throws IOException {
        for (int i = 0; i < edges.length; ++i) {
            edges[i] = parseEdge(in.readLine(), ctx);
        }
    }

    private static void readItineraryIn(int[] itinerary, String line) {
        StringTokenizer st = new StringTokenizer(line);
        for (int i = 0; i < itinerary.length; ++i) {
            itinerary[i] = Integer.parseInt(st.nextToken()) - 1;
        }
    }

    public static void main(String[] args) throws IOException {
        try (BufferedReader in = new BufferedReader(new InputStreamReader(System.in))) {
            // read edges
            int n = Integer.parseInt(in.readLine());
            Edge[] edges = new Edge[n];
            Context ctx = new Context();
            readEdgesIn(edges, in, ctx);

            // relink the graph, input edges
            for (Edge e : edges) {
                e.dst.incoming.add(e);
            }

            // read flights
            int m = Integer.parseInt(in.readLine());
            int[] itinerary = new int[m];
            readItineraryIn(itinerary, in.readLine());
            for (int i : itinerary) {
                edges[i].src.bannedEdge = edges[i];
            }

            // relink the graph, aux edges
            // mark up all possible arrivals
            TimeSpace lastArrival = edges[itinerary[m - 1]].dst;
            ctx.linkAirports(lastArrival.space);

            // navigate
            TimeSpace[] all = ctx.allTimeSpaces();
            for (int i = all.length - 1; i >= 0; --i) {
                all[i].relaxBackwards();
            }

            // find answer
            int answer = 0;
            for (int i : itinerary) {
                if (edges[i].src.unbannedMarker == INF) {
                    System.out.println("stranded");
                    return;
                }
                answer = Math.max(answer, edges[i].src.unbannedMarker - lastArrival.time);
            }

            System.out.println(answer);
        }
    }
}
