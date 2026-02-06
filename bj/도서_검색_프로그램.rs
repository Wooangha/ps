use std::io::{self, Read};

enum Book {
    WoTag(String, String),
    WTag(String, String, Tags),
}
impl Book {
    fn name(&self) -> &String {
        match self {
            Book::WTag(name, _, _) => name,
            Book::WoTag(name, _) => name,
        }
    }
    fn author(&self) -> &String {
        match self {
            Book::WTag(_, author, _) => author,
            Book::WoTag(_, author) => author,
        }
    }
}

enum Tags {
    Tag(String),
    Cons(String, Box<Tags>),
}

enum Method {
    And(Box<Methods>),
    Or(Box<Methods>),
    Not(Box<Method>),

    NameCorrect(String),
    NameInclude(String),
    AuthorCorrect(String),
    TagCorrect(String),
}
enum Methods {
    One(Box<Method>),
    Many(Box<Method>, Box<Methods>),
}
fn split_once(s: &str, delim: char) -> Option<(&str, &str)> {
    let mut it = s.splitn(2, delim);
    let first = it.next()?;
    let second = it.next()?;
    Some((first, second))
}

fn split_methods(query: &str) -> (&str, &str) {
    if query.starts_with("n:")
        || query.starts_with("ni:")
        || query.starts_with("a:")
        || query.starts_with("t:")
    {
        if let Some((s1, s2)) = split_once(query, ',') {
            (s1, s2)
        } else {
            (query, "")
        }
    } else if query.starts_with("A(") || query.starts_with("O(") || query.starts_with("N(") {
        let mut open_cnt = 0;
        let mut idx = 0;
        for a in query.chars() {
            if a == '(' {
                open_cnt += 1;
            } else if a == ')' {
                open_cnt -= 1;
            }
            if open_cnt == 0 && !(idx == 0) {
                break;
            }
            idx += 1
        }
        if idx + 2 >= query.len() {
            (&query[0..(idx + 1)], "")
        } else {
            (&query[0..(idx + 1)], &query[(idx + 2)..])
        }
    } else {
        ("", "")
    }
}

fn parsing_method(query: &str) -> Method {
    if query.starts_with("n:")
        || query.starts_with("ni:")
        || query.starts_with("a:")
        || query.starts_with("t:")
    {
        let (q, s) = split_once(query.trim(), ':').unwrap();
        let s = s.trim().to_string();
        if q == "n" {
            Method::NameCorrect(s)
        } else if q == "ni" {
            Method::NameInclude(s)
        } else if q == "a" {
            Method::AuthorCorrect(s)
        } else {
            Method::TagCorrect(s)
        }
    } else if query.starts_with("A(") || query.starts_with("O(") || query.starts_with("N(") {
        let mut open_cnt = 0;
        let mut idx = 0;
        for a in query.chars() {
            if a == '(' {
                open_cnt += 1;
            } else if a == ')' {
                open_cnt -= 1;
            }
            if open_cnt == 0 && !(idx == 0) {
                break;
            }
            idx += 1
        }
        let s = &query[2..idx];
        if query.starts_with("A(") {
            Method::And(Box::new(parsing_methods(s)))
        } else if query.starts_with("O(") {
            Method::Or(Box::new(parsing_methods(s)))
        } else {
            Method::Not(Box::new(parsing_method(s)))
        }
    } else {
        panic!()
    }
}

fn parsing_methods(query: &str) -> Methods {
    let (method, methods) = split_methods(query);
    if methods == "" {
        Methods::One(Box::new(parsing_method(method)))
    } else {
        let methods = methods.trim();
        Methods::Many(
            Box::new(parsing_method(method)),
            Box::new(parsing_methods(methods)),
        )
    }
}
fn find_method(book: &Book, method: &Method) -> bool {
    match method {
        Method::And(methods) => find_methods(book, methods),
        Method::Or(methods) => {
            fn aux_fn(book: &Book, methods: &Methods) -> bool {
                match methods {
                    Methods::One(m) => find_method(book, m),
                    Methods::Many(m, rest) => find_method(book, m) || aux_fn(book, rest),
                }
            }
            aux_fn(book, methods)
        }
        Method::Not(m) => !find_method(book, m),
        Method::NameCorrect(name) => book.name() == name,
        Method::NameInclude(name) => book.name().contains(name),
        Method::AuthorCorrect(author) => book.author() == author,
        Method::TagCorrect(tag) => match book {
            Book::WTag(_, _, tags) => {
                fn find_tag(ftag: &str, tags: &Tags) -> bool {
                    match tags {
                        Tags::Tag(t) => t == ftag,
                        Tags::Cons(t, rest) => t == ftag || find_tag(ftag, rest),
                    }
                }
                find_tag(tag, tags)
            }
            Book::WoTag(_, _) => false,
        },
    }
}

fn find_methods(book: &Book, methods: &Methods) -> bool {
    match methods {
        Methods::One(m) => find_method(book, m),
        // AND: 전부 true여야 true
        Methods::Many(m, rest) => find_method(book, m) && find_methods(book, rest),
    }
}

fn main() {
    let mut buf = String::new();
    let _ = io::stdin().read_to_string(&mut buf);
    let mut iter = buf.split('\n');
    let n = iter.next().unwrap().trim().parse().unwrap();
    let mut books: Vec<Book> = Vec::new();
    for _ in 0..n {
        let words: Vec<_> = iter.next().unwrap().split(' ').collect();
        let len = words.len();
        let mut words_iter = words.iter();
        let name = words_iter.next().unwrap().trim().to_string();
        let author = words_iter.next().unwrap().trim().to_string();
        let mut tags: Option<Tags> = None;

        for _ in 2..len {
            let tag = words_iter.next().unwrap().trim().to_string();
            if let Some(_tags) = tags {
                tags = Some(Tags::Cons(tag, Box::new(_tags)));
            } else {
                tags = Some(Tags::Tag(tag));
            }
        }
        if let Some(tags) = tags {
            books.push(Book::WTag(name, author, tags));
        } else {
            books.push(Book::WoTag(name, author));
        }
    }
    let m = iter.next().unwrap().trim().parse().unwrap();
    for _ in 0..m {
        let query = iter.next().unwrap();
        let parsed = parsing_methods(query);
        let mut cnt = 0;
        for book in books.iter() {
            if find_methods(book, &parsed) {
                cnt += 1;
            }
        }
        println!("{}", cnt)
    }
}
