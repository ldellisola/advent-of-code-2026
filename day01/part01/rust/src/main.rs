use std::{collections::{BTreeSet, HashMap,}, fmt, fs};


static PATH: &str = "input.txt";

fn main() {
    let contents= fs::read_to_string(PATH).expect("File should exist");

    let lines = contents.split("\n");

    let mut dictionary =  HashMap::new();

    for line in lines  {
        let id = line.parse::<i32>().expect("number");
        dictionary.entry(id).and_modify(|e:&mut i32|  {*e +=1}).or_insert(1);
    }

    let mut a : Vec<(i32, i32)> = dictionary.clone().into_iter().collect();

   a.sort_by_key(|e| -e.1);



    let first1 =  a[0].0;
       println!("{first1}");

    let second1 =  a[1].0;
           println!("{second1}");

    let third1 =  a[2].0;
           println!("{third1}");

    let result1 = first1 * second1 * third1;

    println!("{result1}");


    





}


struct Item {
    pub id: u32,
    pub count: u32
}

impl fmt::Display for Item {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        write!(f, "{} : {}", self.id, self.count)
    }
}




impl PartialEq for Item{
    fn eq(&self, other: &Self) -> bool {
        self.id == other.id && self.count == other.count
    }
}

impl Eq for Item{

}

impl PartialOrd for Item{
    fn partial_cmp(&self, other: &Self) -> Option<std::cmp::Ordering> {
        match self.id.partial_cmp(&other.id) {
            Some(core::cmp::Ordering::Equal) => {}
            ord => return ord,
        }
        self.count.partial_cmp(&other.count)
    }
}

impl  Ord for Item {
    
    fn cmp(&self, other: &Self) -> std::cmp::Ordering {
        self.count.cmp(&other.count)
    }
}

