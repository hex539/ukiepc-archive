pub use self::template::*;
use std::{
    io::{BufWriter, Write, stdin, stdout},
    ops::Add,
};

pub fn floyd<T: Ord + Copy + Add<Output = T>>(matr: &mut [Vec<T>]) {
    for k in 0..matr.len() {
        for i in 0..matr.len() {
            for j in 0..matr.len() {
                let tmp = matr[i][k] + matr[k][j];

                remin(&mut matr[i][j], tmp);
            }
        }
    }
}

fn solve_test(scan: &mut impl Scanner, cout: &mut impl Write) -> Result<(), std::io::Error> {
    let r = scan.next();
    let drinks: Vec<_> = (0..r).map(|_| scan.next::<u32>()).collect();
    let n = scan.next();
    let deadlines: Vec<_> = (0..n).map(|_| scan.next::<u32>()).collect();

    let mut matr = vec![vec![u32::MAX / 2; n]; n];

    let m = scan.next();

    for _edge in 0..m {
        let a = scan.next::<usize>() - 1;
        let b = scan.next::<usize>() - 1;
        let d: u32 = scan.next();

        remin(&mut matr[a][b], d);
        remin(&mut matr[b][a], d);
    }

    floyd(&mut matr);

    for i in 0..matr.len() {
        matr[i][i] = u32::MAX;
    }
    matr[0][0] = 0;

    let mut dp = vec![u32::MAX; n];
    dp[0] = 0;

    let mut ans = 0;

    for d in drinks {
        let mut ndp = vec![u32::MAX; n];

        for v in 0..n {
            for u in 0..n {
                remin(
                    &mut ndp[u],
                    dp[v].saturating_add(matr[v][u]).saturating_add(d),
                );
            }
        }

        for (a, b) in ndp.iter_mut().zip(deadlines.iter()) {
            if *a > *b {
                *a = u32::MAX;
            }
        }

        dp = ndp;

        matr[0][0] = u32::MAX;

        if dp.iter().find(|&&t| t != u32::MAX).is_some() {
            ans += 1;
        } else {
            break;
        }
    }

    writeln!(cout, "{ans}")
}

pub fn solve(scan: &mut impl Scanner, cout: &mut impl Write) {
    let t = 1;

    for _test in 0..t {
        solve_test(scan, cout).unwrap();
    }

    cout.flush().unwrap();
}

#[cfg(feature = "generate")]
pub fn generate(_test: usize, cout: &mut impl Write) -> Result<(), std::io::Error> {
    cout.flush()
}

#[allow(dead_code)]
fn main() {
    solve(
        &mut IOScanner::new(stdin().lock()),
        &mut BufWriter::new(stdout().lock()),
    );
}

pub mod template {
    use std::io::BufRead;
    use std::str::FromStr;

    pub trait Scanner {
        fn checked_next_line(&mut self) -> Option<String>;

        fn checked_next<T: FromStr>(&mut self) -> Option<T>;

        #[allow(dead_code)]
        fn next<T: FromStr>(&mut self) -> T;

        fn seek(&mut self) -> bool;
    }

    pub struct IOScanner<ReadType: BufRead> {
        read: ReadType,
        buffer: Vec<String>,
    }

    impl<ReadType: BufRead> Scanner for IOScanner<ReadType> {
        fn checked_next_line(&mut self) -> Option<String> {
            self.buffer.clear();
            let mut input = String::new();
            if self.read.read_line(&mut input).expect("Failed read") > 0 {
                Some(input)
            } else {
                None
            }
        }

        fn checked_next<T: FromStr>(&mut self) -> Option<T> {
            loop {
                if let Some(token) = self.buffer.pop() {
                    return Some(token.parse().ok().expect("Failed parse"));
                }
                if let Some(input) = self.checked_next_line() {
                    self.buffer = input.split_whitespace().rev().map(String::from).collect();
                } else {
                    return None;
                }
            }
        }

        fn next<T: FromStr>(&mut self) -> T {
            self.checked_next().expect("Read after EOF")
        }

        fn seek(&mut self) -> bool {
            let mut input = String::new();

            while let Ok(cnt) = self.read.read_line(&mut input) {
                if cnt == 0 {
                    break;
                }
                let line = input.trim();
                if !line.is_empty() && line.matches("=").count() == line.len() {
                    return true;
                }
                input.clear();
            }

            false
        }
    }

    impl<ReadType: BufRead> IOScanner<ReadType> {
        pub fn new(read: ReadType) -> IOScanner<ReadType> {
            IOScanner {
                read,
                buffer: Vec::<String>::default(),
            }
        }
    }

    #[allow(dead_code)]
    pub(crate) fn remin<T: Ord>(x: &mut T, y: T) {
        if y < *x {
            *x = y;
        }
    }

    #[allow(dead_code)]
    pub(crate) fn remax<T: Ord>(x: &mut T, y: T) {
        if y > *x {
            *x = y;
        }
    }
}

