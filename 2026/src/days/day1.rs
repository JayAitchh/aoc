use std::collections::HashMap;

pub fn solve(input: &str) {
    let mut counts: HashMap<i32, u32> = HashMap::new();

    for line in input.lines() {
        let num = line.parse::<i32>().unwrap();
        *counts.entry(num).or_insert(0) += 1;
    }

    let mut nums: Vec<&i32> = counts.keys().collect();
    nums.sort_by_key(|k| std::cmp::Reverse(counts[*k]));

    let p1 = nums[0] * nums[1] * nums[2];
    println!("Part one: {p1}");

    let len = nums.len();
    let p2 = nums[len - 1] * nums[len - 2] * nums[len - 3];
    println!("Part two: {p2}");
}
