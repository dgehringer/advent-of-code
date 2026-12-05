mod input;

use crate::input::load_input;
use itertools::Itertools;
use num_bigint::BigUint;
use std::collections::{HashMap, HashSet};
use std::fs;
use std::ops::{Add, Sub};
use std::str::FromStr;

// the input has 20000 characters hence by alternating we fit
type Memory = Vec<Option<u16>>;
type CompactMemory = Vec<u16>;

fn parse(input: &str) -> Memory {
    let mut is_file = true;
    let line = input.lines().take(1).next().unwrap();
    let mut memory: Memory = Vec::with_capacity(input.len() * 10);
    let mut index = 0;
    for char in line.chars() {
        let amount: usize = usize::from_str(&char.to_string()).unwrap();
        if amount == 0 {
            println!("No instructions for handline {} free space {} at index {}", amount, is_file, index);
        }
        if is_file {
            (0..amount).for_each(|_| memory.push(Some(index)));
            index = index + 1;
        } else {
            (0..amount).for_each(|_| memory.push(None));
        }
        is_file = !is_file;
    }
    memory.shrink_to_fit();
    memory
}

fn compactify(memory: &[Option<u16>]) -> CompactMemory {
    let mut offset: usize = 0;
    let mut start = 0usize;
    let mut end = memory.len() - 1;
    let mut compact = CompactMemory::with_capacity(memory.len());

    while let None = &memory[end] {
        end = end - 1
    }

    while start < end {
        while let Some(index) = &memory[start] {
            compact.push(*index);
            // move front pointer
            start += 1;
        }
        if let Some(index) = &memory[end] {
            compact.push(*index);
            end -= 1;
            start += 1;
        } else {
            end -= 1;
        }
    }
    if let Some(index) = &memory[end] {
        compact.push(*index);
    }
    compact
}

fn part1(memory: Memory) -> BigUint {
    compactify(&memory)
        .iter()
        .enumerate()
        .fold(BigUint::from(0u8), |acc, (index, file_index)| {
            acc + BigUint::from(index) * BigUint::from(*file_index)
        })
}

fn main() {
    let input = load_input(2024, 9, None);
    //let input = fs::read_to_string("test").unwrap();
    let memory = parse(&input);
    println!("Part 1: {:?}", part1(memory));
    //println!("Part 2: {:?}", solve(&field, false));
}
