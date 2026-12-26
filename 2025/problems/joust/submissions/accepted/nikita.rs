use self::permutation::Permutation;

pub use self::template::*;
use std::iter::FromIterator;
use std::{
    cmp::Reverse,
    io::{BufWriter, Write, stdin, stdout},
};

fn solve_test(scan: &mut impl Scanner, cout: &mut impl Write) -> Result<(), std::io::Error> {
    fn index(x: char) -> usize {
        (x as u8 - 'a' as u8) as usize
    }

    fn to_char(x: usize) -> char {
        ('a' as u8 + x as u8) as char
    }

    let n = scan.next();

    let mut gr = vec![vec![]; 26];

    for _ in 0..n {
        let a = index(scan.next::<char>());
        let rel = scan.next::<char>();
        let b = index(scan.next::<char>());

        let (v, u) = match rel {
            '<' => (a, b),
            '>' => (b, a),
            _ => unreachable!(),
        };

        gr[v].push(u);
    }

    let mut s: Vec<_> = scan.next::<String>().chars().map(|x| index(x)).collect();

    for i in 0..gr.len() {
        if s.iter().find(|x| **x == i).is_none() {
            gr[i].clear();
        }
    }

    let mut perm = Permutation::from_iter(0..gr.len());

    for j in 0..gr.len() {
        if let Some(t) = (j..gr.len()).find(|&t| {
            gr[perm[t]]
                .iter()
                .find(|&&u| perm.position(u) >= j)
                .is_none()
        }) {
            perm.swap(j, t);
        } else {
            return writeln!(cout, "IMPOSSIBLE");
        }
    }

    s.sort_by_key(|&k| Reverse(perm.position(k)));

    writeln!(
        cout,
        "{}",
        s.into_iter().map(|x| to_char(x)).collect::<String>()
    )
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
    pub mod permutation {
        use std::iter::FromIterator;
        use std::mem;
        use std::ops::Index;

        #[derive(Debug, Default, Clone, Ord, PartialOrd, Eq, PartialEq, Hash)]
        pub struct Permutation {
            order: Vec<usize>,
            positions: Vec<usize>,
        }

        impl FromIterator<usize> for Permutation {
            fn from_iter<T: IntoIterator<Item = usize>>(iter: T) -> Self {
                Self::from_vec(FromIterator::from_iter(iter))
            }
        }

        impl Permutation {
            pub fn new() -> Self {
                Default::default()
            }

            pub fn id(n: usize) -> Self {
                (0..n).collect()
            }

            pub fn from_vec(order: Vec<usize>) -> Self {
                let mut positions = vec![order.len(); order.len()];

                for i in 0..order.len() {
                    debug_assert!(order[i] < order.len());

                    let old = mem::replace(&mut positions[order[i]], i);

                    debug_assert_eq!(old, order.len());
                }

                Self { order, positions }
            }

            pub fn as_vec(&self) -> &Vec<usize> {
                &self.order
            }

            pub fn positions_as_vec(&self) -> &Vec<usize> {
                &self.positions
            }

            pub fn position(&self, index: usize) -> usize {
                self.positions[index]
            }

            pub fn recip(mut self) -> Self {
                mem::swap(&mut self.positions, &mut self.order);

                self
            }

            pub fn swap(&mut self, a: usize, b: usize) {
                self.order.swap(a, b);
                self.positions.swap(self.order[a], self.order[b]);
            }

            pub fn swap_positions(&mut self, a: usize, b: usize) {
                self.positions.swap(a, b);
                self.order.swap(self.positions[a], self.positions[b]);
            }
        }

        impl Index<usize> for Permutation {
            type Output = usize;

            fn index(&self, index: usize) -> &Self::Output {
                &self.order[index]
            }
        }
    }
}

