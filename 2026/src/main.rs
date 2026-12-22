mod days;

fn main() -> Result<(), Box<dyn std::error::Error>> {
    let day: u8 = std::env::args()
        .nth(1)
        .ok_or("missing day number")?
        .parse()?;
    let path = std::env::args().nth(2).ok_or("missing file path")?;
    let input = std::fs::read_to_string(path)?;

    match day {
        1 => {
            days::day1::part_one(&input);
            days::day1::part_two(&input);
        }
        _ => panic!("Invalid day: {day}"),
    }

    Ok(())
}
