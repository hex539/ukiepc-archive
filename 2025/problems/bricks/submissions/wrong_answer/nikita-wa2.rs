use self::modulo::Modulo64;
use self::template::random::*;

pub use self::template::*;
use std::io::{BufWriter, Write, stdin, stdout};

const MOD: u64 = 1e18 as u64 + 3;

type Mod = Modulo64<MOD>;

const X: Mod = Mod::new(682504612915873445);
const Y: Mod = Mod::new(16493552313092131);

fn test_rect(rect: &[[u64; 4]], bb: [u64; 4], t: [u64; 4]) -> bool {
    let rect_hash = |mut rr: [u64; 4]| -> Mod {
        for i in 0..2 {
            remax(&mut rr[i], t[i]);
        }
        for i in 2..4 {
            remin(&mut rr[i], t[i]);
        }

        let w = rr[2].saturating_sub(rr[0]);
        let h = rr[3].saturating_sub(rr[1]);

        let xh = Mod::new(w);
        let yh = Mod::new(h);

        xh * yh
    };

    rect.iter().map(|rect| rect_hash(rect.clone())).sum::<Mod>() == rect_hash(bb)
}

fn solve_test(scan: &mut impl Scanner, cout: &mut impl Write) -> Result<(), std::io::Error> {
    let n = scan.next();
    let rect: Vec<_> = (0..n)
        .map(|_| {
            let mut rr = [0u64; 4];

            for it in &mut rr {
                *it = scan.next();
            }

            for j in 2..rr.len() {
                rr[j] += rr[j - 2];
            }

            rr
        })
        .collect();

    let mut bb = rect[0];

    for rr in rect.iter().copied() {
        for j in 0..2 {
            remin(&mut bb[j], rr[j]);
        }
        for j in 2..bb.len() {
            remax(&mut bb[j], rr[j]);
        }
    }

    let mut rng = Xoshiro256SS::new(736);

    let w = bb[2];
    let h = bb[3];

    if (0..1000)
        .map(|_| {
            let x = rng.gen_modulo(w);
            let y = rng.gen_modulo(h);

            match rng.gen_modulo(4) {
                0 => [0, 0, x, y],
                1 => [x, 0, w, y],
                2 => [x, y, w, h],
                3 => [0, y, x, h],
                _ => unreachable!(),
            }
        })
        .find(|t| !test_rect(&rect, bb, *t))
        .is_none()
    {
        writeln!(cout, "yes")
    } else {
        writeln!(cout, "no")
    }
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
    pub(crate) mod modulo {
        use std::fmt::{Debug, Display, Formatter};
        use std::hash::Hash;
        use std::iter::{Product, Sum};
        use std::ops::{Add, AddAssign, Div, DivAssign, Mul, MulAssign, Neg, Sub, SubAssign};

        #[allow(dead_code)]
        pub trait ModuloBound:
            Debug
            + Default
            + Display
            + Copy
            + Clone
            + Eq
            + PartialEq
            + Hash
            + Add<Output = Self>
            + AddAssign
            + Div<Output = Self>
            + DivAssign
            + Mul<Output = Self>
            + MulAssign
            + Neg
            + Sub<Output = Self>
            + SubAssign
            + Product
            + Sum
        {
        }

        impl<
            T: Debug
                + Default
                + Display
                + Copy
                + Clone
                + Eq
                + PartialEq
                + Hash
                + Add<Output = Self>
                + AddAssign
                + Div<Output = Self>
                + DivAssign
                + Mul<Output = Self>
                + MulAssign
                + Neg
                + Sub<Output = Self>
                + SubAssign
                + Product
                + Sum,
        > ModuloBound for T
        {
        }

        macro_rules! impl_ref_modulo_binary_op {
            ($name:ident, $mod_ty:ty, $op_trait:ident, $op_fn:ident) => {
                impl<const MOD: $mod_ty> $op_trait<&$name<MOD>> for $name<MOD> {
                    type Output = <$name<MOD> as $op_trait<$name<MOD>>>::Output;

                    fn $op_fn(self, rhs: &$name<MOD>) -> Self::Output {
                        self.$op_fn(*rhs)
                    }
                }

                impl<'a, const MOD: $mod_ty> $op_trait<$name<MOD>> for &'a $name<MOD> {
                    type Output = <$name<MOD> as $op_trait<$name<MOD>>>::Output;

                    fn $op_fn(self, rhs: $name<MOD>) -> Self::Output {
                        (*self).$op_fn(rhs)
                    }
                }

                impl<'a, const MOD: $mod_ty> $op_trait<&$name<MOD>> for &'a $name<MOD> {
                    type Output = <$name<MOD> as $op_trait<$name<MOD>>>::Output;

                    fn $op_fn(self, rhs: &$name<MOD>) -> Self::Output {
                        (*self).$op_fn(*rhs)
                    }
                }
            };
        }

        macro_rules! impl_ref_modulo_op_assign {
            ($name:ident, $mod_ty:ty, $op_trait:ident, $op_fn:ident) => {
                impl<const MOD: $mod_ty> $op_trait<&Self> for $name<MOD> {
                    fn $op_fn(&mut self, rhs: &Self) {
                        self.$op_fn(*rhs)
                    }
                }
            };
        }

        macro_rules! modulo {
            ($name:ident, $small:ty, $big:ty) => {
                impl<const MOD: $small> $name<MOD> {
                    pub const ZERO: $name<MOD> = Self::new(0);
                    pub const ONE: $name<MOD> = Self::new(1);
                    pub const TWO: $name<MOD> = Self::new(2);

                    pub const fn new_unchecked(r: $small) -> Self {
                        debug_assert!(r < MOD);

                        Self { r }
                    }

                    pub const fn new(r: $small) -> Self {
                        Self { r: r % MOD }
                    }

                    pub const fn unwrap(self) -> $small {
                        self.r
                    }

                    pub fn pow(self, y: $small) -> Self {
                        if y == 0 {
                            Self::ONE
                        } else if y % 2 == 0 {
                            self.pow(y / 2).sqr()
                        } else {
                            self * self.pow(y - 1)
                        }
                    }

                    pub fn recip(self) -> Self {
                        self.pow(MOD - 2)
                    }

                    pub fn sqr(self) -> Self {
                        self * self
                    }
                }

                impl<const MOD: $small> From<$small> for $name<MOD> {
                    fn from(r: $small) -> Self {
                        Self::new(r)
                    }
                }

                impl<const MOD: $small> From<$name<MOD>> for $small {
                    fn from(m: $name<MOD>) -> Self {
                        m.r
                    }
                }

                impl<const MOD: $small> Mul for $name<MOD> {
                    type Output = $name<MOD>;

                    fn mul(self, rhs: Self) -> Self::Output {
                        Self::new_unchecked(
                            (self.r as $big * rhs.r as $big % MOD as $big) as $small,
                        )
                    }
                }

                impl_ref_modulo_binary_op!($name, $small, Mul, mul);

                impl<const MOD: $small> MulAssign for $name<MOD> {
                    fn mul_assign(&mut self, rhs: Self) {
                        *self = *self * rhs;
                    }
                }

                impl_ref_modulo_op_assign!($name, $small, MulAssign, mul_assign);

                impl<const MOD: $small> Div for $name<MOD> {
                    type Output = $name<MOD>;

                    fn div(self, rhs: Self) -> Self::Output {
                        self * rhs.recip()
                    }
                }

                impl_ref_modulo_binary_op!($name, $small, Div, div);

                impl<const MOD: $small> DivAssign for $name<MOD> {
                    fn div_assign(&mut self, rhs: Self) {
                        *self = *self / rhs;
                    }
                }

                impl_ref_modulo_op_assign!($name, $small, DivAssign, div_assign);

                impl<const MOD: $small> AddAssign for $name<MOD> {
                    fn add_assign(&mut self, rhs: Self) {
                        let (tmp, flag) = self.r.overflowing_add(rhs.r);

                        self.r = if tmp >= MOD || flag {
                            tmp.wrapping_sub(MOD)
                        } else {
                            tmp
                        }
                    }
                }

                impl_ref_modulo_op_assign!($name, $small, AddAssign, add_assign);

                impl<const MOD: $small> SubAssign for $name<MOD> {
                    fn sub_assign(&mut self, rhs: Self) {
                        if self.r < rhs.r {
                            self.r = self.r.wrapping_add(MOD);
                        }

                        self.r = self.r.wrapping_sub(rhs.r);
                    }
                }

                impl_ref_modulo_op_assign!($name, $small, SubAssign, sub_assign);

                impl<const MOD: $small> Add for $name<MOD> {
                    type Output = Self;

                    fn add(mut self, rhs: Self) -> Self::Output {
                        self += rhs;

                        self
                    }
                }

                impl_ref_modulo_binary_op!($name, $small, Add, add);

                impl<const MOD: $small> Sub for $name<MOD> {
                    type Output = Self;

                    fn sub(mut self, rhs: Self) -> Self::Output {
                        self -= rhs;

                        self
                    }
                }

                impl_ref_modulo_binary_op!($name, $small, Sub, sub);

                impl<const MOD: $small> Neg for $name<MOD> {
                    type Output = Self;

                    fn neg(self) -> Self::Output {
                        if self.r == 0 {
                            self
                        } else {
                            Self::new_unchecked(MOD - self.r)
                        }
                    }
                }

                impl<const MOD: $small> Neg for &$name<MOD> {
                    type Output = $name<MOD>;

                    fn neg(self) -> Self::Output {
                        (*self).neg()
                    }
                }

                impl<const MOD: $small> Sum for $name<MOD> {
                    fn sum<I: Iterator<Item = Self>>(iter: I) -> Self {
                        iter.fold(Self::ZERO, |a, b| a + b)
                    }
                }

                impl<const MOD: $small> Product for $name<MOD> {
                    fn product<I: Iterator<Item = Self>>(iter: I) -> Self {
                        iter.fold(Self::ONE, |a, b| a * b)
                    }
                }

                impl<const MOD: $small> Display for $name<MOD> {
                    fn fmt(&self, f: &mut Formatter<'_>) -> std::fmt::Result {
                        Display::fmt(&self.r, f)
                    }
                }
            };
        }

        #[derive(Copy, Clone, Debug, Default, Eq, PartialEq, Hash)]
        pub struct Modulo8<const MOD: u8> {
            r: u8,
        }

        #[derive(Copy, Clone, Debug, Default, Eq, PartialEq, Hash)]
        pub struct Modulo16<const MOD: u16> {
            r: u16,
        }

        #[derive(Copy, Clone, Debug, Default, Eq, PartialEq, Hash)]
        pub struct Modulo32<const MOD: u32> {
            r: u32,
        }

        #[derive(Copy, Clone, Debug, Default, Eq, PartialEq, Hash)]
        pub struct Modulo64<const MOD: u64> {
            r: u64,
        }

        modulo!(Modulo8, u8, u16);
        modulo!(Modulo16, u16, u32);
        modulo!(Modulo32, u32, u64);
        modulo!(Modulo64, u64, u128);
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

