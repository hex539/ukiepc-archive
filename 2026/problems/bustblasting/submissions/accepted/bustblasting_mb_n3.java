import java.io.*;
import java.util.*;

public class bustblasting_mb_n3 {
    static int[][] readProjection(String line) {
        StringTokenizer st = new StringTokenizer(line);
        int n = Integer.parseInt(st.nextToken());
        int[][] result = new int[n][2];
        for (int i = 0; i < n; ++i) {
            result[i][0] = Integer.parseInt(st.nextToken());
            result[i][1] = Integer.parseInt(st.nextToken());
        }
        return result;
    }

    static class Indexer {
        private final int[] reindex = new int[20001];
        private int[] backIndex;
        private int maxCoordinate = 0;
        Indexer() {
            Arrays.fill(reindex, -1);
        }

        void accept(int coordinate) {
            reindex[coordinate + 10000] = 0;
        }

        void build() {
            for (int i = 0; i < reindex.length; ++i) {
                if (reindex[i] != -1) {
                    reindex[i] = maxCoordinate;
                    ++maxCoordinate;
                }
            }
            backIndex = new int[maxCoordinate];
            for (int i = 0; i < reindex.length; ++i) {
                if (reindex[i] != -1) {
                    backIndex[reindex[i]] = i;
                }
            }
        }

        int back(int coordinate) {
            return backIndex[coordinate] - 10000;
        }

        int fetch(int coordinate) {
            return reindex[coordinate + 10000];
        }

        int max() {
            return maxCoordinate;
        }
    }

    static boolean[][] buildMask(int[][] chain, int xMax, int yMax) {
        boolean[][] rv = new boolean[xMax][yMax];
        int[] slices = new int[chain.length];
        for (int x = 0; x < xMax; ++x) {
            int nSlices = 0;
            for (int i = 0; i < chain.length; ++i) {
                int[] p0 = chain[i];
                int[] p1 = chain[(i + 1) % chain.length];
                if (p0[0] <= x && p1[0] > x || p0[0] > x && p1[0] <= x) {
                    slices[nSlices] = p0[1];
                    ++nSlices;
                }
            }
            if (nSlices % 2 != 0) throw new AssertionError();
            Arrays.sort(slices, 0, nSlices);
            boolean[] row = rv[x];
            for (int i = 0; i < nSlices; i += 2) {
                Arrays.fill(row, slices[i], slices[i + 1], true);
            }
        }
        return rv;
    }

    public static void main(String[] args) throws IOException {
        try (BufferedReader in = new BufferedReader(new InputStreamReader(System.in))) {
            int[][] xy = readProjection(in.readLine());
            int[][] zy = readProjection(in.readLine());
            int[][] xz = readProjection(in.readLine());

            // reindex the thing
            Indexer ix = new Indexer(), iy = new Indexer(), iz = new Indexer();
            for (int[] p : xy) {
                ix.accept(p[0]);
                iy.accept(p[1]);
            }
            for (int[] p : zy) {
                iz.accept(p[0]);
                iy.accept(p[1]);
            }
            for (int[] p : xz) {
                ix.accept(p[0]);
                iz.accept(p[1]);
            }
            ix.build();
            iy.build();
            iz.build();
            for (int[] p : xy) {
                p[0] = ix.fetch(p[0]);
                p[1] = iy.fetch(p[1]);
            }
            for (int[] p : zy) {
                p[0] = iz.fetch(p[0]);
                p[1] = iy.fetch(p[1]);
            }
            for (int[] p : xz) {
                p[0] = ix.fetch(p[0]);
                p[1] = iz.fetch(p[1]);
            }

            // bulid the masks
            boolean[][] mxy = buildMask(xy, ix.max(), iy.max());
            boolean[][] mzy = buildMask(zy, iz.max(), iy.max());
            boolean[][] mxz = buildMask(xz, ix.max(), iz.max());

            long answer = 0;
            for (int x = 0; x < ix.max(); ++x) {
                for (int y = 0; y < iy.max(); ++y) {
                    if (!mxy[x][y]) continue;
                    for (int z = 0; z < iz.max(); ++z) {
                        if (mzy[z][y] && mxz[x][z]) {
                            long wx = ix.back(x + 1) - ix.back(x);
                            long wy = iy.back(y + 1) - iy.back(y);
                            long wz = iz.back(z + 1) - iz.back(z);
                            answer += wx * wy * wz;
                        }
                    }
                }
            }
            System.out.println(answer);
        }
    }
}
