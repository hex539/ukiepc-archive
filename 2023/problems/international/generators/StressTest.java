import java.lang.reflect.*;
import java.io.*;
import java.util.*;

public class StressTest {
    static final int MAX_COORD = 10000;
    static boolean validateRawInput(int[] rawInput) {
        for (int i : rawInput) {
            if (i < 1 || i > MAX_COORD) {
                return false;
            }
        }
        for (int offset = 0; offset < 18; offset += 9) {
            for (int l = 0; l < 2; ++l) {
                int xl = rawInput[offset + 3 * l];
                int yl = rawInput[offset + 3 * l + 1];
                int rl = rawInput[offset + 3 * l + 2];
                for (int r = l + 1; r < 3; ++r) {
                    int xr = rawInput[offset + 3 * r];
                    int yr = rawInput[offset + 3 * r + 1];
                    int rr = rawInput[offset + 3 * r + 2];
                    if ((xl - xr) * (xl - xr) + (yl - yr) * (yl - yr) <= (rl + rr) * (rl + rr)) {
                        return false;
                    }
                }
            }
        }
        return true;
    }

    static void printTest(int[] rawInput) {
        for (int i = 0; i < rawInput.length; ++i) {
            System.out.print(" ");
            System.out.print(rawInput[i]);
            if (i % 3 == 2 && i + 1 < rawInput.length) {
                System.out.print(" ");
            }
        }
        System.out.println();
    }

    static class Invoker {
        final String name;
        final Method method;

        Invoker(String className) throws Exception {
            this.name = className;
            Class<?> clazz = Class.forName(className);
            this.method = clazz.getMethod("match", int[].class);
        }

        boolean run(int[] rawInput) throws Exception {
            Object result = method.invoke(null, rawInput);
            return result != null;
        }

        public String toString() {
            return name;
        }
    }

    static Boolean runAllInvokers(int[] rawInput, Invoker[] invokers) {
        boolean firstResponse;
        try {
            firstResponse = invokers[0].run(rawInput);
        } catch (Exception ex) {
            printTest(rawInput);
            System.out.println("Failure of the first invoker (" + invokers[0] + ")!");
            ex.printStackTrace();
            System.exit(1);
            return null;
        }
        boolean testPrinted = false;
        for (int i = 1; i < invokers.length; ++i) {
            try {
                boolean ithResponse = invokers[i].run(rawInput);
                if (ithResponse != firstResponse) {
                    if (!testPrinted) {
                        testPrinted = true;
                        printTest(rawInput);
                    }
                    System.out.println("  Wrong answer by " + invokers[i]);
                }
            } catch (Exception ex) {
                if (!testPrinted) {
                    testPrinted = true;
                    printTest(rawInput);
                }
                System.out.println("  Failure answer by " + invokers[i]);
            }
        }
        return testPrinted ? null : firstResponse;
    }

    static void findDifference(Invoker[] invokers, Random random) {
        long nTries = 0;
        while (true) {
            int[] rawInput = new int[18];
            for (int i = 0; i < rawInput.length; ++i) {
                rawInput[i] = random.nextInt(MAX_COORD) + 1;
            }
            if (!validateRawInput(rawInput)) {
                continue;
            }
            runAllInvokers(rawInput, invokers);
            if (++nTries % 10000 == 0) {
                System.out.println(nTries + "...");
            }
        }
    }

    static void findDifferenceFixed(Invoker[] invokers, Random random) {
        long nTries = 0;
        long nTrue = 0, nFalse = 0;
        while (true) {
            double R = 4500;
            double a0 = random.nextDouble();
            double a1 = a0 + Math.PI * 2 / 3;
            double a2 = a1 + Math.PI * 2 / 3;
            int r = random.nextInt(500) + 1;
            double r0 = R - random.nextDouble() * 10;
            double r1 = R - random.nextDouble() * 10;
            double r2 = R - random.nextDouble() * 10;
            int[] rawInput = new int[18];
            rawInput[9] = 5000 + (int) (r0 * Math.cos(a0) + random.nextDouble() * 10 - 5);
            rawInput[10] = 5000 + (int) (r0 * Math.sin(a0) + random.nextDouble() * 10 - 5);
            rawInput[11] = 1 + random.nextInt(r);
            rawInput[12] = 5000 + (int) (r1 * Math.cos(a1) + random.nextDouble() * 10 - 5);
            rawInput[13] = 5000 + (int) (r1 * Math.sin(a1) + random.nextDouble() * 10 - 5);
            rawInput[14] = 1 + random.nextInt(r);
            rawInput[15] = 5000 + (int) (r2 * Math.cos(a2) + random.nextDouble() * 10 - 5);
            rawInput[16] = 5000 + (int) (r2 * Math.sin(a2) + random.nextDouble() * 10 - 5);
            rawInput[17] = 1 + random.nextInt(r);

            rawInput[0] = 5000 + (int) (r0 * Math.cos(a1) + random.nextDouble() * 10 - 5);
            rawInput[1] = 5000 + (int) (r0 * Math.sin(a1) + random.nextDouble() * 10 - 5);
            rawInput[2] = 1 + random.nextInt(rawInput[11]);
            rawInput[3] = 5000 + (int) (r1 * Math.cos(a2) + random.nextDouble() * 10 - 5);
            rawInput[4] = 5000 + (int) (r1 * Math.sin(a2) + random.nextDouble() * 10 - 5);
            rawInput[5] = 1 + random.nextInt(rawInput[14]);
            rawInput[6] = 5000 + (int) (r2 * Math.cos(a0) + random.nextDouble() * 10 - 5);
            rawInput[7] = 5000 + (int) (r2 * Math.sin(a0) + random.nextDouble() * 10 - 5);
            rawInput[8] = 1 + random.nextInt(rawInput[17]);

            if (!validateRawInput(rawInput)) {
                continue;
            }
            boolean rv = runAllInvokers(rawInput, invokers);
            if (rv) {
                ++nTrue;
            } else {
                ++nFalse;
            }
            if (++nTries % 1000 == 0) {
                System.out.println(nTries + ", " + nTrue + " YES, " + nFalse + " NO...");
            }
        }
    }

    static void findExtended(Invoker[] invokers, Random random) {
        while (true) {
            int[] rawInput = new int[18];
            for (int i = 0; i < rawInput.length; ++i) {
                rawInput[i] = random.nextInt(MAX_COORD) + 1;
            }
            if (!validateRawInput(rawInput)) {
                continue;
            }
            Boolean firstRun = runAllInvokers(rawInput, invokers);
            if (firstRun == null) {
                return;
            }
            if (firstRun) {
                System.out.println("'Yes' found, extending...");
                int nTries = 0;
                while (true) {
                    int index = random.nextInt(3);
                    if (rawInput[2 + 3 * index] < MAX_COORD) {
                        ++rawInput[2 + 3 * index];
                    } else {
                        ++nTries;
                        if (nTries > 100) {
                            break;
                        } else {
                            continue;
                        }
                    }
                    nTries = 0;
                    Boolean nextRun = runAllInvokers(rawInput, invokers);
                    if (nextRun == null) {
                        return;
                    }
                    if (!nextRun) {
                        System.out.println(" 'No' found");
                        System.out.print(" First No:");
                        printTest(rawInput);
                        System.out.print(" Last Yes:");
                        --rawInput[2 + 3 * index];
                        printTest(rawInput);
                        break;
                    }
                }
            }
        }
    }

    public static void main(String[] args) throws Exception {
        String mode = args[0];
        long seed = Long.parseLong(args[1]);
        Invoker[] invokers = new Invoker[args.length - 2];
        for (int i = 2; i < args.length; ++i) {
            invokers[i - 2] = new Invoker(args[i]);
        }
        Random random = new Random(seed);
        switch (mode) {
            case "difference":
                findDifference(invokers, random);
                break;
            case "difference-fixed":
                findDifferenceFixed(invokers, random);
                break;
            case "extended":
                findExtended(invokers, random);
                break;
        }
    }
}
