use std::collections::HashMap;

const PATTERN: &[u8] = b"roygbv";
const VALUE: &[u8] = b"rvbgyo";

pub fn solve(input: &str) {
    part_one(input);
    part_two(input);
}

fn part_one(input: &str) {
    for line in input.lines() {
        let mut sum: u32 = 0;
        let mut pos = 0;

        for instr in line.chars() {
            let mut dist = 0;
            for _ in 0..=PATTERN.len() {
                pos = (pos + 1) % PATTERN.len();
                dist += 1;
                if PATTERN[pos] == instr as u8 {
                    break;
                }
            }
            sum += dist;
        }

        println!("Part one: {sum}");
    }
}

fn part_two(input: &str) {
    for mut line in input.lines() {
        let mut map: HashMap<char, u32> = HashMap::with_capacity(PATTERN.len());
        let mut sum: u32 = 0;
        let mut pos = 0;

        for instr in line.chars() {
            *map.entry(instr).or_insert(0) += 1;
        }

        let mut instructions: Vec<char> = vec![];
        for i in VALUE {
            let c = *i as char;
            for _ in 0..*map.get(&c).unwrap_or(&0) {
                instructions.push(c);
            }
        }

        for instr in instructions {
            let mut dist = 0;
            for _ in 0..=PATTERN.len() {
                pos = (pos + 1) % PATTERN.len();
                dist += 1;
                if PATTERN[pos] == instr as u8 {
                    break;
                }
            }
            sum += dist;
        }

        println!("Part two: {sum}");
    }
}
