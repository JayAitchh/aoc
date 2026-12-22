const PATTERN: &[u8] = b"roygbv";

pub fn solve(input: &str) {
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
