use std::collections::HashMap;

pub fn part_one(input: &str) {
    let mut counts: HashMap<i32, u32> = HashMap::new();

    for line in input.lines() {
        let num = line.parse::<i32>().unwrap();
        *counts.entry(num).or_insert(0) += 1;
    }

    let mut nums: Vec<&i32> = counts.keys().collect();
    nums.sort_by_key(|k| std::cmp::Reverse(counts[*k]));

    let rv = nums[0] * nums[1] * nums[2];
    println!("Part one: {rv}");
}

pub fn part_two(input: &str) {
    // println!("{input}");
}
