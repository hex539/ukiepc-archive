use self::graph::Edge;

use self::graph::make_rooted;

use self::template::read_graph::*;
pub use self::template::*;
use std::collections::VecDeque;
use std::io::{BufWriter, Write, stdin, stdout};

fn dfs(tree: &[Vec<impl Edge>], order: &mut Vec<usize>, times: &mut [(usize, usize)], v: usize) {
    times[v].0 = order.len();
    order.push(v);

    for e in &tree[v] {
        dfs(tree, order, times, e.to());
    }

    times[v].1 = order.len();
}

fn bfs(tree: &[Vec<impl Edge>], order: &mut Vec<usize>) {
    let mut q = VecDeque::new();
    q.push_back(0);

    while let Some(v) = q.pop_front() {
        order.push(v);

        for e in &tree[v] {
            q.push_back(e.to());
        }
    }
}

fn solve_test(scan: &mut impl Scanner, cout: &mut impl Write) -> Result<(), std::io::Error> {
    let n = scan.next();
    let k = scan.next::<usize>() - 1;

    let mut tree = read_general_graph::<i32, false, 1>(scan, n, n - 1);
    make_rooted(&mut tree, 0);

    for row in &mut tree {
        row.sort();
    }

    let tree = tree;

    let mut dfs_order = Vec::with_capacity(n);
    let mut times = vec![(usize::MAX, usize::MAX); n];
    let mut bfs_order = Vec::with_capacity(n);

    dfs(&tree, &mut dfs_order, &mut times, 0);
    bfs(&tree, &mut bfs_order);

    writeln!(
        cout,
        "{}",
        bfs_order
            .iter()
            .copied()
            .enumerate()
            .filter_map(|(ind, v)| {
                if times[v].0 <= times[k].0 && times[k].0 < times[v].1 {
                    Some(ind + times[k].0 - times[v].0)
                } else {
                    None
                }
            })
            .min()
            .unwrap()
            + 1
    )?;

    let mut bfs_dist = vec![0; n];

    for v in bfs_order.iter().copied().take_while(|&v| v != k) {
        bfs_dist[v] = 1;
    }

    for v in bfs_order.into_iter().rev() {
        for e in &tree[v] {
            bfs_dist[v] += bfs_dist[e.to()];
        }
    }

    writeln!(
        cout,
        "{}",
        dfs_order
            .into_iter()
            .enumerate()
            .filter_map(|(ind, v)| {
                if times[v].0 <= times[k].0 && times[k].0 < times[v].1 {
                    Some(ind + bfs_dist[v])
                } else {
                    None
                }
            })
            .min()
            .unwrap()
            + 1
    )
}

pub fn solve(scan: &mut impl Scanner, cout: &mut impl Write) {
    let t = 1;

    for _test in 0..t {
        solve_test(scan, cout).unwrap();
    }

    cout.flush().unwrap();
}

fn pseudocode<const DFS: bool>(tree: &[Vec<impl Edge>], start: usize) -> Vec<usize> {
    let mut waiting = VecDeque::new();
    let mut order = Vec::new();

    waiting.push_back(start);

    while !waiting.is_empty() {
        let node = if DFS {
            waiting.pop_back()
        } else {
            waiting.pop_front()
        }
        .unwrap();

        order.push(node);

        if DFS {
            for neigh in tree[node].iter().rev() {
                waiting.push_back(neigh.to());
            }
        } else {
            for neigh in &tree[node] {
                waiting.push_back(neigh.to());
            }
        }
    }

    order
}

fn stress_test(scan: &mut impl Scanner, cout: &mut impl Write) -> Result<(), std::io::Error> {
    let n = scan.next();
    let k = scan.next::<usize>() - 1;

    let mut tree = read_general_graph::<i32, false, 1>(scan, n, n - 1);
    make_rooted(&mut tree, 0);

    let tree = tree;

    fn run<const F: bool, const S: bool>(tree: &[Vec<impl Edge>], k: usize) -> usize {
        pseudocode::<F>(&tree, 0)
            .into_iter()
            .enumerate()
            .filter_map(|(ind, v)| {
                pseudocode::<S>(&tree, v)
                    .into_iter()
                    .position(|u| u == k)
                    .map(|x| x + ind)
            })
            .min()
            .unwrap()
            + 1
    }

    writeln!(cout, "{}", run::<false, true>(&tree, k))?;
    writeln!(cout, "{}", run::<true, false>(&tree, k))
}

pub fn stress(scan: &mut impl Scanner, cout: &mut impl Write) {
    let t = 1;

    for _test in 0..t {
        stress_test(scan, cout).unwrap();
    }

    cout.flush().unwrap();
}

#[cfg(feature = "generate")]
pub fn generate(test: usize, cout: &mut impl Write) -> Result<(), std::io::Error> {
    use self::template::random::*;
    use crate::h::dsu::DSUContainer;

    let mut rng = Xoshiro256SS::new(test as u64);

    let n = 5;
    let k = rng.gen_range(1..=n);

    writeln!(cout, "{n} {k}")?;

    let mut dsu = DSUContainer::from_iter(0..n);

    for _ in 1..n {
        let mut a = 0;
        let mut b = 0;

        while !dsu.unite(a, b) {
            a = rng.gen_modulo(n) as usize;
            b = rng.gen_modulo(n) as usize;
        }

        writeln!(cout, "{} {}", a + 1, b + 1);
    }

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
    #[allow(dead_code)]
    pub(crate) mod dsu {
        use self::Node::{Link, Value};
        use std::cell::Cell;
        use std::hash::{Hash, Hasher};
        use std::iter::FromIterator;
        use std::mem;
        use std::ops::{AddAssign, Index, IndexMut};

        #[derive(Debug, Default, Copy, Clone, Ord, PartialOrd, Eq, PartialEq, Hash)]
        pub struct Nothing {}

        impl AddAssign for Nothing {
            fn add_assign(&mut self, _rhs: Self) {}
        }

        #[derive(Debug, Clone, Ord, PartialOrd, Eq, PartialEq)]
        enum Node<T: AddAssign> {
            Value(usize, T),
            Link(Cell<usize>),
        }

        impl<T: AddAssign + Default> Default for Node<T> {
            fn default() -> Self {
                Value(1, T::default())
            }
        }

        impl<T: AddAssign> From<T> for Node<T> {
            fn from(value: T) -> Self {
                Value(1, value)
            }
        }

        #[derive(Debug, Default, Clone, Ord, PartialOrd, Eq, PartialEq)]
        pub struct DSUContainer<T: AddAssign> {
            values: Vec<Node<T>>,
            components: usize,
        }

        impl<T: Hash + AddAssign> Hash for DSUContainer<T> {
            fn hash<H: Hasher>(&self, state: &mut H) {
                for j in 0..self.len() {
                    self[j].hash(state)
                }
            }
        }

        impl<T: AddAssign> Index<usize> for DSUContainer<T> {
            type Output = T;

            fn index(&self, index: usize) -> &Self::Output {
                match &self.values[self.class(index)] {
                    Value(_, x) => x,
                    Link(_) => {
                        unreachable!()
                    }
                }
            }
        }

        impl<T: AddAssign> IndexMut<usize> for DSUContainer<T> {
            fn index_mut(&mut self, index: usize) -> &mut Self::Output {
                let v = self.class(index);

                match &mut self.values[v] {
                    Value(_, x) => x,
                    Link(_) => {
                        unreachable!()
                    }
                }
            }
        }

        impl<T: AddAssign> FromIterator<T> for DSUContainer<T> {
            fn from_iter<I: IntoIterator<Item = T>>(iter: I) -> Self {
                let values = Vec::from_iter(iter.into_iter().map(|value| Value(1, value)));
                let components = values.len();

                Self { values, components }
            }
        }

        impl<T: AddAssign + Clone> DSUContainer<T> {
            pub fn from_elem(elem: T, n: usize) -> Self {
                Self {
                    values: vec![Value(1, elem); n],
                    components: n,
                }
            }
        }

        impl<T: AddAssign> DSUContainer<T> {
            pub fn new() -> Self {
                Self {
                    values: Vec::new(),
                    components: 0,
                }
            }

            pub fn with_capacity(capacity: usize) -> Self {
                Self {
                    values: Vec::with_capacity(capacity),
                    components: 0,
                }
            }

            pub fn push(&mut self, value: T) {
                self.components += 1;
                self.values.push(Value(1, value));
            }

            pub fn len(&self) -> usize {
                self.values.len()
            }

            pub fn is_empty(&self) -> bool {
                self.values.is_empty()
            }

            pub fn clear(&mut self) {
                self.components = 0;
                self.values.clear()
            }

            pub fn class(&self, v: usize) -> usize {
                match &self.values[v] {
                    Value(_, _) => v,
                    Link(l) => {
                        let ans = self.class(l.get());

                        l.replace(ans);

                        ans
                    }
                }
            }

            pub fn class_len(&mut self, mut v: usize) -> usize {
                v = self.class(v);

                match &self.values[v] {
                    Value(ans, _) => *ans,
                    Link(_) => {
                        unreachable!()
                    }
                }
            }

            pub fn unite(&mut self, mut a: usize, mut b: usize) -> bool {
                a = self.class(a);
                b = self.class(b);

                if a == b {
                    return false;
                }

                if self.class_len(a) < self.class_len(b) {
                    mem::swap(&mut a, &mut b);
                }

                let tmp = mem::replace(&mut self.values[b], Link(Cell::new(a)));
                match &mut self.values[a] {
                    Value(weight, value) => match tmp {
                        Value(add_weight, add_value) => {
                            *weight += add_weight;
                            *value += add_value;
                        }
                        Link(_) => {
                            unreachable!()
                        }
                    },
                    Link(_) => {
                        unreachable!()
                    }
                }

                self.components -= 1;

                true
            }

            pub fn components(&self) -> usize {
                self.components
            }
        }

        #[macro_export]
        macro_rules! dsu {
        () => (DSUContainer::new());
        ($elem:expr; $n:expr) => (DSUContainer::from_elem($elem, $n));
        ($($x:expr),+ $(,)?) => (DSUContainer::from_iter([$($x),+].into_iter()));
    }
        pub(crate) use dsu;
    }
    #[allow(dead_code)]
    pub(crate) mod graph {
        pub trait Edge {
            fn to(&self) -> usize;
        }

        pub trait WeightedEdge<T>: Edge {
            fn weight(&self) -> &T;
            fn weight_mut(&mut self) -> &mut T;
        }

        impl<E: Edge, W> Edge for (E, W) {
            fn to(&self) -> usize {
                self.0.to()
            }
        }

        impl<E: Edge, W> WeightedEdge<W> for (E, W) {
            fn weight(&self) -> &W {
                &self.1
            }

            fn weight_mut(&mut self) -> &mut W {
                &mut self.1
            }
        }

        macro_rules! edge_impl {
            ($t:ty) => {
                impl Edge for $t {
                    fn to(&self) -> usize {
                        *self as usize
                    }
                }
            };
        }

        edge_impl!(usize);
        edge_impl!(isize);
        edge_impl!(u8);
        edge_impl!(i8);
        edge_impl!(u16);
        edge_impl!(i16);
        edge_impl!(u32);
        edge_impl!(i32);
        edge_impl!(u64);
        edge_impl!(i64);
        edge_impl!(u128);
        edge_impl!(i128);

        fn make_rooted_dfs(tree: &mut Vec<Vec<impl Edge>>, v: usize, p: usize) {
            tree[v].retain(|val| val.to() != p);

            for i in 0..tree[v].len() {
                make_rooted_dfs(tree, tree[v][i].to(), v);
            }
        }

        #[allow(dead_code)]
        pub fn make_rooted(tree: &mut Vec<Vec<impl Edge>>, root: usize) {
            make_rooted_dfs(tree, root, usize::MAX);
        }
    }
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
    pub(crate) mod read_graph {
        use std::convert::TryFrom;
        use std::fmt::Debug;
        use std::str::FromStr;

        use super::Scanner;

        pub fn read_general_graph<
            T: TryFrom<usize> + Clone,
            const DIRECTED: bool,
            const INDEXING: usize,
        >(
            scan: &mut impl Scanner,
            n: usize,
            m: usize,
        ) -> Vec<Vec<T>>
        where
            <T as TryFrom<usize>>::Error: Debug,
        {
            let mut ans = vec![vec![]; n];

            for _edge in 0..m {
                let a = scan.next::<usize>() - INDEXING;
                let b = scan.next::<usize>() - INDEXING;

                ans[a].push(T::try_from(b).unwrap());
                if !DIRECTED {
                    ans[b].push(T::try_from(a).unwrap());
                }
            }

            ans
        }

        pub fn read_general_weighted_graph<
            T: TryFrom<usize> + Clone,
            W: Clone + FromStr,
            const DIRECTED: bool,
            const INDEXING: usize,
        >(
            scan: &mut impl Scanner,
            n: usize,
            m: usize,
        ) -> Vec<Vec<(T, W)>>
        where
            <T as TryFrom<usize>>::Error: Debug,
        {
            let mut ans = vec![vec![]; n];

            for _edge in 0..m {
                let a = scan.next::<usize>() - INDEXING;
                let b = scan.next::<usize>() - INDEXING;
                let w: W = scan.next();

                if !DIRECTED {
                    ans[b].push((T::try_from(a).unwrap(), w.clone()));
                }
                ans[a].push((T::try_from(b).unwrap(), w));
            }

            ans
        }

        #[allow(dead_code)]
        pub fn read_tree<T: TryFrom<usize> + Clone, const INDEXING: usize>(
            scan: &mut impl Scanner,
        ) -> Vec<Vec<T>>
        where
            <T as TryFrom<usize>>::Error: Debug,
        {
            let n: usize = scan.next();
            let m = n.saturating_sub(1);

            read_general_graph::<T, false, INDEXING>(scan, n, m)
        }

        #[allow(dead_code)]
        pub fn read_graph<T: TryFrom<usize> + Clone, const INDEXING: usize>(
            scan: &mut impl Scanner,
        ) -> Vec<Vec<T>>
        where
            <T as TryFrom<usize>>::Error: Debug,
        {
            let n = scan.next();
            let m = scan.next();

            read_general_graph::<T, false, INDEXING>(scan, n, m)
        }

        #[allow(dead_code)]
        pub fn read_digraph<T: TryFrom<usize> + Clone, const INDEXING: usize>(
            scan: &mut impl Scanner,
        ) -> Vec<Vec<T>>
        where
            <T as TryFrom<usize>>::Error: Debug,
        {
            let n = scan.next();
            let m = scan.next();

            read_general_graph::<T, true, INDEXING>(scan, n, m)
        }

        #[allow(dead_code)]
        pub fn read_weighted_tree<
            T: TryFrom<usize> + Clone,
            W: FromStr + Clone,
            const INDEXING: usize,
        >(
            scan: &mut impl Scanner,
        ) -> Vec<Vec<(T, W)>>
        where
            <T as TryFrom<usize>>::Error: Debug,
        {
            let n: usize = scan.next();
            let m = n.saturating_sub(1);

            read_general_weighted_graph::<T, W, false, INDEXING>(scan, n, m)
        }

        #[allow(dead_code)]
        pub fn read_weighted_graph<
            T: TryFrom<usize> + Clone,
            W: FromStr + Clone,
            const INDEXING: usize,
        >(
            scan: &mut impl Scanner,
        ) -> Vec<Vec<(T, W)>>
        where
            <T as TryFrom<usize>>::Error: Debug,
        {
            let n = scan.next();
            let m = scan.next();

            read_general_weighted_graph::<T, W, false, INDEXING>(scan, n, m)
        }

        #[allow(dead_code)]
        pub fn read_weighted_digraph<
            T: TryFrom<usize> + Clone,
            W: FromStr + Clone,
            const INDEXING: usize,
        >(
            scan: &mut impl Scanner,
        ) -> Vec<Vec<(T, W)>>
        where
            <T as TryFrom<usize>>::Error: Debug,
        {
            let n = scan.next();
            let m = scan.next();

            read_general_weighted_graph::<T, W, true, INDEXING>(scan, n, m)
        }
    }

    pub(crate) mod random {
        use std::collections::Bound;
        use std::ops::RangeBounds;

        #[derive(Debug, Clone, Ord, PartialOrd, Eq, PartialEq, Hash)]
        pub struct Xoshiro256SS {
            state: [u64; 4],
        }

        #[allow(dead_code)]
        impl Xoshiro256SS {
            fn splitmix64(state: &mut u64) -> u64 {
                *state = state.wrapping_add(0x9E3779B97f4A7C15u64);
                let mut result = state.clone();
                result = (result ^ (result >> 30)).wrapping_mul(0xBF58476D1CE4E5B9);
                result = (result ^ (result >> 27)).wrapping_mul(0x94D049BB133111EB);
                result ^ (result >> 31)
            }

            pub fn new(mut seed: u64) -> Self {
                let mut state = [0; 4];

                for it in &mut state {
                    *it = Self::splitmix64(&mut seed);
                }

                Self { state }
            }

            pub fn generate(&mut self) -> u64 {
                let s = &mut self.state;
                let result = s[1].wrapping_mul(5).rotate_left(7).wrapping_mul(9);
                let t = s[1] << 17;

                s[2] ^= s[0];
                s[3] ^= s[1];
                s[1] ^= s[2];
                s[0] ^= s[3];

                s[2] ^= t;
                s[3] = s[3].rotate_left(45);

                result
            }

            pub fn gen_modulo(&mut self, modulo: u64) -> u64 {
                self.generate() % modulo
            }

            pub fn gen_range(&mut self, range: impl RangeBounds<u64>) -> u64 {
                if range.start_bound() == Bound::Unbounded && range.end_bound() == Bound::Unbounded
                {
                    return self.generate();
                }

                let start = match range.start_bound() {
                    Bound::Included(x) => *x,
                    Bound::Excluded(x) => x + 1,
                    Bound::Unbounded => 0,
                };

                let len = match range.end_bound() {
                    Bound::Included(x) => x.wrapping_add(1),
                    Bound::Excluded(x) => *x,
                    Bound::Unbounded => 0,
                }
                .wrapping_sub(start);

                self.gen_modulo(len) + start
            }

            pub fn shuffle<T>(&mut self, arr: &mut [T]) {
                for i in 1..arr.len() {
                    arr.swap(i, self.gen_modulo((i + 1) as u64) as usize);
                }
            }
        }
    }
}

