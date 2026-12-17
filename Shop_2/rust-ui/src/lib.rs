use eframe::egui;
use std::collections::HashMap;
use std::panic::{catch_unwind, AssertUnwindSafe};

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
enum Role {
    SuperAdmin,
    Admin,
    User,
}

impl Role {
    fn label(self) -> &'static str {
        match self {
            Self::SuperAdmin => "Суперадминистратор",
            Self::Admin => "Администратор",
            Self::User => "Сотрудник",
        }
    }
}

#[derive(Clone)]
struct User {
    id: u64,
    login: String,
    password: String,
    role: Role,
    sales: f64,
    fine: f64,
}

struct Product {
    id: u64,
    name: String,
    quantity: u64,
    price: f64,
}

#[derive(Clone, Copy)]
enum Payment {
    Cash,
    Card,
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
enum ShopError {
    EmptyCart,
    MissingProduct,
    InsufficientStock,
    InvalidPrice,
    InvalidAmount,
    InsufficientCash,
    NotEnoughChange,
    CapacityExceeded,
}

struct Store {
    products: Vec<Product>,
    users: Vec<User>,
    next_product_id: u64,
    next_user_id: u64,
    max_capacity: u64,
    cash_income: f64,
    card_income: f64,
    cash_box: f64,
}

impl Store {
    fn empty() -> Self {
        let mut store = Self::new();
        store.products.clear();
        store.next_product_id = 1;
        store
    }

    fn new() -> Self {
        let products = [
            ("Токен Алиса AI", 500, 100.0),
            ("Токен Алиса AI PRO", 500, 200.0),
            ("Токен Алиса AI SUPER", 500, 300.0),
            ("Токен Deep Seek V3", 500, 400.0),
            ("Токен Deep Seek V4", 500, 400.0),
            ("Токен Deep Seek V5", 500, 500.0),
            ("Токен Гига Чат V2", 500, 300.0),
            ("Токен Гига Чат V3", 500, 400.0),
            ("Chat GPT PRO", 500, 500.0),
            ("Chat GPT5 PRO", 500, 50000.0),
        ]
        .into_iter()
        .enumerate()
        .map(|(index, (name, quantity, price))| Product {
            id: index as u64 + 1,
            name: name.to_owned(),
            quantity,
            price,
        })
        .collect();

        Self {
            products,
            users: vec![
                User {
                    id: 0,
                    login: "Admin".to_owned(),
                    password: "Admin".to_owned(),
                    role: Role::SuperAdmin,
                    sales: 0.0,
                    fine: 0.0,
                },
                User {
                    id: 1,
                    login: "User 1".to_owned(),
                    password: "User 1".to_owned(),
                    role: Role::Admin,
                    sales: 0.0,
                    fine: 0.0,
                },
                User {
                    id: 2,
                    login: "User 2".to_owned(),
                    password: "User 2".to_owned(),
                    role: Role::User,
                    sales: 0.0,
                    fine: 0.0,
                },
            ],
            next_product_id: 11,
            next_user_id: 3,
            max_capacity: u64::MAX,
            cash_income: 0.0,
            card_income: 0.0,
            cash_box: 60_000.0,
        }
    }

    fn stock_count(&self) -> u64 {
        self.products
            .iter()
            .fold(0, |total, product| total.saturating_add(product.quantity))
    }

    fn add_stock(&mut self, product_id: u64, amount: u64) -> Result<(), ShopError> {
        let new_total = self
            .stock_count()
            .checked_add(amount)
            .ok_or(ShopError::CapacityExceeded)?;
        if new_total > self.max_capacity {
            return Err(ShopError::CapacityExceeded);
        }
        let product = self
            .products
            .iter_mut()
            .find(|product| product.id == product_id)
            .ok_or(ShopError::MissingProduct)?;
        product.quantity = product
            .quantity
            .checked_add(amount)
            .ok_or(ShopError::CapacityExceeded)?;
        Ok(())
    }

    fn remove_stock(&mut self, product_id: u64, amount: u64) -> Result<(), ShopError> {
        let product = self
            .products
            .iter_mut()
            .find(|product| product.id == product_id)
            .ok_or(ShopError::MissingProduct)?;
        if amount > product.quantity {
            return Err(ShopError::InsufficientStock);
        }
        product.quantity -= amount;
        Ok(())
    }

    fn complete_sale(
        &mut self,
        cart: &[(u64, u64)],
        payment: Payment,
        tendered: f64,
        user_id: u64,
    ) -> Result<f64, ShopError> {
        if cart.is_empty() {
            return Err(ShopError::EmptyCart);
        }

        let mut quantities = HashMap::<u64, u64>::new();
        for &(product_id, quantity) in cart {
            if quantity == 0 {
                return Err(ShopError::InvalidAmount);
            }
            let total_quantity = quantities.entry(product_id).or_default();
            *total_quantity = total_quantity
                .checked_add(quantity)
                .ok_or(ShopError::InvalidAmount)?;
        }

        let mut total = 0.0;
        for (&product_id, &quantity) in &quantities {
            let product = self
                .products
                .iter()
                .find(|product| product.id == product_id)
                .ok_or(ShopError::MissingProduct)?;
            if quantity > product.quantity {
                return Err(ShopError::InsufficientStock);
            }
            if !product.price.is_finite() || product.price < 0.0 {
                return Err(ShopError::InvalidPrice);
            }
            total += product.price * quantity as f64;
        }

        if !total.is_finite() || total <= 0.0 {
            return Err(ShopError::InvalidPrice);
        }
        if matches!(payment, Payment::Cash) {
            if !tendered.is_finite() || tendered < total {
                return Err(ShopError::InsufficientCash);
            }
            if tendered - total > self.cash_box {
                return Err(ShopError::NotEnoughChange);
            }
        }

        for (product_id, quantity) in quantities {
            let product = self
                .products
                .iter_mut()
                .find(|product| product.id == product_id)
                .expect("validated product exists");
            product.quantity -= quantity;
        }
        if let Some(user) = self.users.iter_mut().find(|user| user.id == user_id) {
            user.sales += total;
        }
        match payment {
            Payment::Cash => {
                self.cash_income += total;
                self.cash_box += total;
            }
            Payment::Card => self.card_income += total,
        }
        Ok(total)
    }
}

fn valid_password(password: &str) -> bool {
    (8..=16).contains(&password.chars().count())
        && password
            .chars()
            .any(|character| character.is_ascii_lowercase())
        && password
            .chars()
            .any(|character| character.is_ascii_uppercase())
        && password.chars().any(|character| character.is_ascii_digit())
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
enum Page {
    Sales,
    Inventory,
    Accounts,
    Report,
}

struct ShopApp {
    store: Store,
    current_user: Option<u64>,
    login: String,
    password: String,
    page: Page,
    message: Option<String>,
    product_name: String,
    product_quantity: String,
    product_price: String,
    stock_product_id: String,
    stock_quantity: String,
    account_login: String,
    account_password: String,
    account_role: Role,
    account_fine: String,
    password_drafts: HashMap<u64, String>,
    cart: Vec<(u64, u64)>,
    cash_tendered: String,
    max_capacity_input: String,
    storage_initialized: bool,
}

impl Default for ShopApp {
    fn default() -> Self {
        Self {
            store: Store::new(),
            current_user: None,
            login: String::new(),
            password: String::new(),
            page: Page::Sales,
            message: None,
            product_name: String::new(),
            product_quantity: String::new(),
            product_price: String::new(),
            stock_product_id: String::new(),
            stock_quantity: String::new(),
            account_login: String::new(),
            account_password: String::new(),
            account_role: Role::User,
            account_fine: String::new(),
            password_drafts: HashMap::new(),
            cart: Vec::new(),
            cash_tendered: String::new(),
            max_capacity_input: u64::MAX.to_string(),
            storage_initialized: false,
        }
    }
}

impl ShopApp {
    fn role(&self) -> Role {
        self.current_user
            .and_then(|id| self.store.users.iter().find(|user| user.id == id))
            .map_or(Role::User, |user| user.role)
    }

    fn set_message(&mut self, result: Result<(), ShopError>) {
        self.message = Some(match result {
            Ok(()) => "Операция выполнена".to_owned(),
            Err(error) => match error {
                ShopError::EmptyCart => "Корзина пуста".to_owned(),
                ShopError::MissingProduct => "Товар не найден".to_owned(),
                ShopError::InsufficientStock => "Недостаточно товара на складе".to_owned(),
                ShopError::InvalidPrice => "Некорректная цена".to_owned(),
                ShopError::InvalidAmount => "Введите корректное количество".to_owned(),
                ShopError::InsufficientCash => "Внесенной суммы недостаточно".to_owned(),
                ShopError::NotEnoughChange => "В кассе недостаточно сдачи".to_owned(),
                ShopError::CapacityExceeded => "Превышен лимит склада".to_owned(),
            },
        });
    }

    fn login_view(&mut self, ui: &mut egui::Ui) {
        ui.vertical_centered(|ui| {
            ui.add_space(60.0);
            ui.heading("Магазин");
            ui.label("Войдите под своей учетной записью");
            ui.add_space(16.0);
            ui.label("Логин");
            ui.add(egui::TextEdit::singleline(&mut self.login).desired_width(260.0));
            ui.label("Пароль");
            ui.add(
                egui::TextEdit::singleline(&mut self.password)
                    .password(true)
                    .desired_width(260.0),
            );
            if ui.button("Войти").clicked() {
                if let Some(user) = self
                    .store
                    .users
                    .iter()
                    .find(|user| user.login == self.login && user.password == self.password)
                {
                    self.current_user = Some(user.id);
                    self.page = Page::Sales;
                    self.password.clear();
                    self.message = None;
                } else {
                    self.message = Some("Неверный логин или пароль".to_owned());
                }
            }
            if let Some(message) = &self.message {
                ui.colored_label(egui::Color32::LIGHT_RED, message);
            }
        });
    }

    fn storage_setup_view(&mut self, ui: &mut egui::Ui) {
        ui.vertical_centered(|ui| {
            ui.add_space(60.0);
            ui.heading("Настройка склада");
            ui.label("Выберите начальный вариант склада");
            ui.add_space(16.0);
            if ui.button("Создать стандартный склад").clicked() {
                self.storage_initialized = true;
            }
            if ui.button("Создать пустой склад").clicked() {
                self.store = Store::empty();
                self.storage_initialized = true;
            }
        });
    }

    fn navigation(&mut self, ui: &mut egui::Ui) {
        ui.horizontal(|ui| {
            ui.heading("Магазин");
            ui.separator();
            let role = self.role();
            ui.selectable_value(&mut self.page, Page::Sales, "Продажи");
            if role != Role::User {
                ui.selectable_value(&mut self.page, Page::Inventory, "Склад");
                ui.selectable_value(&mut self.page, Page::Accounts, "Сотрудники");
                ui.selectable_value(&mut self.page, Page::Report, "Отчет");
            }
            ui.separator();
            if let Some(user) = self
                .current_user
                .and_then(|id| self.store.users.iter().find(|user| user.id == id))
            {
                ui.label(format!("{} — {}", user.login, user.role.label()));
            }
            if ui.button("Выйти").clicked() {
                self.current_user = None;
                self.cart.clear();
                self.page = Page::Sales;
            }
        });
    }

    fn sales_view(&mut self, ui: &mut egui::Ui) {
        ui.heading("Продажа");
        ui.label("Выберите товары, затем завершите оплату.");
        egui::ScrollArea::vertical().show(ui, |ui| {
            egui::Grid::new("sales_products")
                .striped(true)
                .show(ui, |ui| {
                    ui.strong("Товар");
                    ui.strong("Остаток");
                    ui.strong("Цена");
                    ui.strong("");
                    ui.end_row();
                    for product in &self.store.products {
                        ui.label(&product.name);
                        ui.label(product.quantity.to_string());
                        ui.label(format!("{:.2}", product.price));
                        let cart_quantity = self
                            .cart
                            .iter()
                            .find(|(product_id, _)| *product_id == product.id)
                            .map_or(0, |(_, quantity)| *quantity);
                        if ui
                            .add_enabled(
                                cart_quantity < product.quantity,
                                egui::Button::new("В корзину"),
                            )
                            .clicked()
                        {
                            if let Some((_, quantity)) =
                                self.cart.iter_mut().find(|(id, _)| *id == product.id)
                            {
                                *quantity += 1;
                            } else {
                                self.cart.push((product.id, 1));
                            }
                        }
                        ui.end_row();
                    }
                });
        });

        ui.separator();
        ui.strong("Корзина");
        let mut remove_from_cart = None;
        let mut total = 0.0;
        for (index, (product_id, quantity)) in self.cart.iter().enumerate() {
            if let Some(product) = self.store.products.iter().find(|p| p.id == *product_id) {
                let line_total = product.price * *quantity as f64;
                total += line_total;
                ui.horizontal(|ui| {
                    ui.label(format!(
                        "{} × {} — {:.2}",
                        product.name, quantity, line_total
                    ));
                    if ui.button("Убрать").clicked() {
                        remove_from_cart = Some(index);
                    }
                });
            }
        }
        if let Some(index) = remove_from_cart {
            self.cart.remove(index);
        }
        ui.strong(format!("Итого: {:.2}", total));
        ui.horizontal(|ui| {
            ui.label("Наличные от покупателя:");
            ui.add(
                egui::TextEdit::singleline(&mut self.cash_tendered)
                    .desired_width(120.0)
                    .hint_text("Сумма"),
            );
            if ui.button("Оплатить наличными").clicked() {
                self.finish_sale(Payment::Cash);
            }
            if ui.button("Оплатить картой").clicked() {
                self.finish_sale(Payment::Card);
            }
            if ui.button("Отменить продажу").clicked() {
                self.cart.clear();
                self.message = Some("Продажа отменена".to_owned());
            }
        });
    }

    fn finish_sale(&mut self, payment: Payment) {
        let tendered = if matches!(payment, Payment::Cash) {
            match self.cash_tendered.trim().parse::<f64>() {
                Ok(amount) => amount,
                Err(_) => {
                    self.message = Some("Введите сумму оплаты".to_owned());
                    return;
                }
            }
        } else {
            0.0
        };
        let user_id = self.current_user.unwrap_or_default();
        match self
            .store
            .complete_sale(&self.cart, payment, tendered, user_id)
        {
            Ok(total) => {
                self.cart.clear();
                self.cash_tendered.clear();
                self.message = Some(format!("Продажа завершена на сумму {:.2}", total));
            }
            Err(error) => self.set_message(Err(error)),
        }
    }

    fn inventory_view(&mut self, ui: &mut egui::Ui) {
        ui.heading("Склад");
        ui.horizontal(|ui| {
            ui.label(format!(
                "Остаток: {} / {}",
                self.store.stock_count(),
                self.store.max_capacity
            ));
            if self.role() == Role::SuperAdmin {
                ui.label("Новый лимит:");
                ui.add(
                    egui::TextEdit::singleline(&mut self.max_capacity_input).desired_width(120.0),
                );
                if ui.button("Изменить лимит").clicked() {
                    match self.max_capacity_input.parse::<u64>() {
                        Ok(limit) if limit >= self.store.stock_count() => {
                            self.store.max_capacity = limit;
                            self.message = Some("Лимит склада изменен".to_owned());
                        }
                        _ => {
                            self.message = Some(
                                "Лимит должен быть числом и не меньше текущего остатка".to_owned(),
                            );
                        }
                    }
                }
            }
        });

        let current_role = self.role();
        let current_stock = self.store.stock_count();
        let max_capacity = self.store.max_capacity;
        let mut delete_product = None;
        let mut stock_action = None;
        egui::ScrollArea::vertical().show(ui, |ui| {
            egui::Grid::new("inventory").striped(true).show(ui, |ui| {
                ui.strong("ID");
                ui.strong("Название");
                ui.strong("Количество");
                ui.strong("Цена");
                ui.strong("Операции");
                ui.end_row();
                for product in &mut self.store.products {
                    ui.label(product.id.to_string());
                    if current_role == Role::SuperAdmin {
                        ui.add(egui::TextEdit::singleline(&mut product.name).desired_width(220.0));
                    } else {
                        ui.label(&product.name);
                    }
                    ui.label(product.quantity.to_string());
                    if current_role == Role::SuperAdmin {
                        ui.add(
                            egui::DragValue::new(&mut product.price)
                                .range(0.01..=1_000_000_000.0)
                                .speed(1.0),
                        );
                    } else {
                        ui.label(format!("{:.2}", product.price));
                    }
                    ui.horizontal(|ui| {
                        if ui
                            .add_enabled(current_stock < max_capacity, egui::Button::new("+1"))
                            .clicked()
                        {
                            stock_action = Some((product.id, true));
                        }
                        if ui
                            .add_enabled(product.quantity > 0, egui::Button::new("-1"))
                            .clicked()
                        {
                            stock_action = Some((product.id, false));
                        }
                        if current_role == Role::SuperAdmin && ui.button("Удалить товар").clicked()
                        {
                            delete_product = Some(product.id);
                        }
                    });
                    ui.end_row();
                }
            });
        });
        if let Some(id) = delete_product {
            self.store.products.retain(|product| product.id != id);
            self.cart.retain(|(product_id, _)| *product_id != id);
        }
        if let Some((id, is_restock)) = stock_action {
            let result = if is_restock {
                self.store.add_stock(id, 1)
            } else {
                self.store.remove_stock(id, 1)
            };
            self.set_message(result);
        }

        ui.horizontal(|ui| {
            ui.label("ID товара:");
            ui.add(egui::TextEdit::singleline(&mut self.stock_product_id).desired_width(80.0));
            ui.label("Количество:");
            ui.add(egui::TextEdit::singleline(&mut self.stock_quantity).desired_width(100.0));
            if ui.button("Пополнить").clicked() {
                self.change_stock(true);
            }
            if ui.button("Списать").clicked() {
                self.change_stock(false);
            }
        });

        ui.separator();
        if current_role == Role::SuperAdmin {
            ui.strong("Добавить новый товар");
            ui.horizontal(|ui| {
                ui.add(
                    egui::TextEdit::singleline(&mut self.product_name)
                        .desired_width(220.0)
                        .hint_text("Название"),
                );
                ui.add(
                    egui::TextEdit::singleline(&mut self.product_quantity)
                        .desired_width(100.0)
                        .hint_text("Количество"),
                );
                ui.add(
                    egui::TextEdit::singleline(&mut self.product_price)
                        .desired_width(100.0)
                        .hint_text("Цена"),
                );
                if ui.button("Добавить").clicked() {
                    self.add_product();
                }
            });
        }
    }

    fn add_product(&mut self) {
        let quantity = match self.product_quantity.parse::<u64>() {
            Ok(quantity) => quantity,
            Err(_) => {
                self.message = Some("Введите корректное количество".to_owned());
                return;
            }
        };
        let price = match self.product_price.parse::<f64>() {
            Ok(price) if price.is_finite() && price > 0.0 => price,
            _ => {
                self.message = Some("Введите корректную цену".to_owned());
                return;
            }
        };
        let name = self.product_name.trim();
        if !(3..=40).contains(&name.chars().count()) {
            self.message = Some("Название должно содержать от 3 до 40 символов".to_owned());
            return;
        }
        if self
            .store
            .products
            .iter()
            .any(|product| product.name.eq_ignore_ascii_case(name))
        {
            self.message = Some("Товар с таким названием уже существует".to_owned());
            return;
        }
        match self.store.stock_count().checked_add(quantity) {
            Some(total) if total <= self.store.max_capacity => {}
            _ => {
                self.message = Some("Превышен лимит склада".to_owned());
                return;
            }
        }
        self.store.products.push(Product {
            id: self.store.next_product_id,
            name: name.to_owned(),
            quantity,
            price,
        });
        self.store.next_product_id += 1;
        self.product_name.clear();
        self.product_quantity.clear();
        self.product_price.clear();
        self.message = Some("Товар добавлен".to_owned());
    }

    fn change_stock(&mut self, is_restock: bool) {
        let product_id = self.stock_product_id.parse::<u64>();
        let quantity = self.stock_quantity.parse::<u64>();
        let result = match (product_id, quantity) {
            (Ok(product_id), Ok(quantity)) if quantity > 0 => {
                if is_restock {
                    self.store.add_stock(product_id, quantity)
                } else {
                    self.store.remove_stock(product_id, quantity)
                }
            }
            _ => Err(ShopError::InvalidAmount),
        };
        self.set_message(result);
    }

    fn accounts_view(&mut self, ui: &mut egui::Ui) {
        ui.heading("Сотрудники и аккаунты");
        let current_role = self.role();
        let current_id = self.current_user.unwrap_or_default();
        let mut delete_user = None;
        let mut password_update = None;
        let (users, password_drafts) = (&mut self.store.users, &mut self.password_drafts);
        egui::ScrollArea::vertical().show(ui, |ui| {
            egui::Grid::new("accounts").striped(true).show(ui, |ui| {
                ui.strong("ID");
                ui.strong("Логин");
                ui.strong("Новая роль");
                ui.strong("Пароль");
                ui.strong("Штраф");
                ui.strong("Действие");
                ui.end_row();
                for user in users {
                    ui.label(user.id.to_string());
                    ui.label(&user.login);
                    if current_role == Role::SuperAdmin && user.id != current_id {
                        egui::ComboBox::from_id_salt(("role", user.id))
                            .selected_text(user.role.label())
                            .show_ui(ui, |ui| {
                                ui.selectable_value(&mut user.role, Role::User, Role::User.label());
                                ui.selectable_value(
                                    &mut user.role,
                                    Role::Admin,
                                    Role::Admin.label(),
                                );
                            });
                    } else {
                        ui.label(user.role.label());
                    }
                    let can_change_password = current_role == Role::SuperAdmin
                        || user.id == current_id
                        || (current_role == Role::Admin && user.role == Role::User);
                    if can_change_password {
                        let draft = password_drafts
                            .entry(user.id)
                            .or_insert_with(|| user.password.clone());
                        ui.add(
                            egui::TextEdit::singleline(draft)
                                .password(true)
                                .desired_width(120.0),
                        );
                        if ui.button("Сохранить пароль").clicked() {
                            if valid_password(draft) {
                                password_update = Some((user.id, draft.clone()));
                            } else {
                                self.message = Some(
                                    "Пароль: 8–16 символов, нужны строчная, заглавная буквы и цифра"
                                        .to_owned(),
                                );
                            }
                        }
                    } else {
                        ui.label("••••••••");
                    }
                    if current_role == Role::SuperAdmin {
                        ui.add(
                            egui::DragValue::new(&mut user.fine)
                                .range(0.0..=1_000_000_000.0)
                                .speed(1.0),
                        );
                    } else {
                        ui.label(format!("{:.2}", user.fine));
                    }
                    if current_role == Role::SuperAdmin && user.id != current_id {
                        if ui.button("Удалить").clicked() {
                            delete_user = Some(user.id);
                        }
                    } else {
                        ui.label("");
                    }
                    ui.end_row();
                }
            });
        });
        if let Some(id) = delete_user {
            self.store.users.retain(|user| user.id != id);
            self.password_drafts.remove(&id);
        }
        if let Some((id, password)) = password_update {
            if let Some(user) = self.store.users.iter_mut().find(|user| user.id == id) {
                user.password = password;
                self.message = Some("Пароль изменен".to_owned());
            }
        }

        if current_role == Role::SuperAdmin || current_role == Role::Admin {
            ui.separator();
            ui.strong("Создать аккаунт");
            ui.horizontal(|ui| {
                ui.add(
                    egui::TextEdit::singleline(&mut self.account_login)
                        .desired_width(150.0)
                        .hint_text("Логин (5–12 символов)"),
                );
                ui.add(
                    egui::TextEdit::singleline(&mut self.account_password)
                        .password(true)
                        .desired_width(150.0)
                        .hint_text("Пароль (8–16 символов)"),
                );
                if current_role == Role::SuperAdmin {
                    egui::ComboBox::from_id_salt("new_user_role")
                        .selected_text(self.account_role.label())
                        .show_ui(ui, |ui| {
                            ui.selectable_value(
                                &mut self.account_role,
                                Role::User,
                                Role::User.label(),
                            );
                            ui.selectable_value(
                                &mut self.account_role,
                                Role::Admin,
                                Role::Admin.label(),
                            );
                        });
                }
                if ui.button("Создать").clicked() {
                    self.create_account(current_role);
                }
            });
        }
    }

    fn create_account(&mut self, creator_role: Role) {
        let login = self.account_login.trim();
        let password = self.account_password.as_str();
        if !(5..=12).contains(&login.chars().count())
            || login.chars().any(char::is_whitespace)
            || self.store.users.iter().any(|user| user.login == login)
        {
            self.message = Some("Логин должен быть уникальным и содержать 5–12 символов".into());
            return;
        }
        if !valid_password(password) {
            self.message =
                Some("Пароль: 8–16 символов, нужны строчная, заглавная буквы и цифра".into());
            return;
        }
        let role = if creator_role == Role::SuperAdmin {
            self.account_role
        } else {
            Role::User
        };
        self.store.users.push(User {
            id: self.store.next_user_id,
            login: login.to_owned(),
            password: password.to_owned(),
            role,
            sales: 0.0,
            fine: 0.0,
        });
        self.store.next_user_id += 1;
        self.account_login.clear();
        self.account_password.clear();
        self.message = Some("Аккаунт создан".to_owned());
    }

    fn report_view(&mut self, ui: &mut egui::Ui) {
        ui.heading("Отчет о выручке");
        if self.role() != Role::User {
            ui.label(format!("Наличные: {:.2}", self.store.cash_income));
            ui.label(format!("Безналичная оплата: {:.2}", self.store.card_income));
            ui.label(format!(
                "Общая выручка: {:.2}",
                self.store.cash_income + self.store.card_income
            ));
            ui.label(format!("Наличные в кассе: {:.2}", self.store.cash_box));
        }
        ui.separator();
        if let Some(user) = self
            .current_user
            .and_then(|id| self.store.users.iter().find(|user| user.id == id))
        {
            ui.label(format!("Ваши продажи: {:.2}", user.sales));
            ui.label(format!("Ваши штрафы: {:.2}", user.fine));
        }
        if self.role() == Role::SuperAdmin || self.role() == Role::Admin {
            ui.separator();
            ui.strong("Продажи сотрудников");
            for user in &self.store.users {
                ui.label(format!("{}: {:.2}", user.login, user.sales));
            }
        }
        ui.separator();
        ui.horizontal(|ui| {
            ui.label("Добавить/списать штраф сотруднику (SuperAdmin):");
            ui.add(
                egui::TextEdit::singleline(&mut self.account_login)
                    .desired_width(100.0)
                    .hint_text("ID"),
            );
            ui.add(
                egui::TextEdit::singleline(&mut self.account_fine)
                    .desired_width(100.0)
                    .hint_text("Сумма"),
            );
            if ui
                .add_enabled(
                    self.role() == Role::SuperAdmin,
                    egui::Button::new("Начислить"),
                )
                .clicked()
            {
                let id = self.account_login.parse::<u64>();
                let amount = self.account_fine.parse::<f64>();
                match (id, amount) {
                    (Ok(id), Ok(amount)) if amount.is_finite() && amount >= 0.0 => {
                        if let Some(user) = self.store.users.iter_mut().find(|user| user.id == id) {
                            user.fine += amount;
                            self.message = Some("Штраф начислен".to_owned());
                        } else {
                            self.message = Some("Сотрудник не найден".to_owned());
                        }
                    }
                    _ => self.message = Some("Введите корректные ID и сумму".to_owned()),
                }
            }
        });
    }
}

impl eframe::App for ShopApp {
    fn ui(&mut self, ui: &mut egui::Ui, _frame: &mut eframe::Frame) {
        if !self.storage_initialized {
            self.storage_setup_view(ui);
            return;
        }
        if self.current_user.is_none() {
            self.login_view(ui);
            return;
        }
        if self.role() == Role::User
            && matches!(self.page, Page::Inventory | Page::Accounts | Page::Report)
        {
            self.page = Page::Sales;
        }
        self.navigation(ui);
        if self.current_user.is_none() {
            return;
        }
        ui.separator();
        match self.page {
            Page::Sales => self.sales_view(ui),
            Page::Inventory => self.inventory_view(ui),
            Page::Accounts => self.accounts_view(ui),
            Page::Report => self.report_view(ui),
        }
        if let Some(message) = &self.message {
            ui.separator();
            ui.label(message);
        }
    }
}

fn run_gui() -> i32 {
    let options = eframe::NativeOptions {
        viewport: egui::ViewportBuilder::default()
            .with_inner_size([1100.0, 760.0])
            .with_min_inner_size([800.0, 600.0]),
        ..Default::default()
    };
    match eframe::run_native(
        "Shop",
        options,
        Box::new(|_creation_context| Ok(Box::<ShopApp>::default())),
    ) {
        Ok(()) => 0,
        Err(error) => {
            eprintln!("Не удалось запустить графический интерфейс: {error}");
            1
        }
    }
}

#[no_mangle]
pub extern "C" fn shop_gui_run() -> i32 {
    match catch_unwind(AssertUnwindSafe(run_gui)) {
        Ok(status) => status,
        Err(_) => {
            eprintln!("Графический интерфейс завершился с паникой");
            2
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn restocking_respects_capacity_and_updates_inventory() {
        let mut store = Store::new();
        store.max_capacity = store.stock_count() + 2;

        assert_eq!(store.add_stock(1, 2), Ok(()));
        assert_eq!(store.products[0].quantity, 502);
        assert_eq!(store.add_stock(1, 1), Err(ShopError::CapacityExceeded));
    }

    #[test]
    fn sale_updates_stock_and_income_only_after_valid_payment() {
        let mut store = Store::new();
        let initial_stock = store.products[0].quantity;

        assert_eq!(
            store.complete_sale(&[(1, 2)], Payment::Cash, 100.0, 1),
            Err(ShopError::InsufficientCash)
        );
        assert_eq!(store.products[0].quantity, initial_stock);
        assert_eq!(store.cash_income, 0.0);

        assert_eq!(
            store.complete_sale(&[(1, 2)], Payment::Cash, 250.0, 1),
            Ok(200.0)
        );
        assert_eq!(store.products[0].quantity, initial_stock - 2);
        assert_eq!(store.cash_income, 200.0);
        assert_eq!(store.users[1].sales, 200.0);
    }

    #[test]
    fn product_removal_cannot_make_inventory_negative() {
        let mut store = Store::new();
        assert_eq!(
            store.remove_stock(1, 501),
            Err(ShopError::InsufficientStock)
        );
        assert_eq!(store.products[0].quantity, 500);
        assert_eq!(store.remove_stock(1, 10), Ok(()));
        assert_eq!(store.products[0].quantity, 490);
    }

    #[test]
    fn custom_storage_starts_empty() {
        let store = Store::empty();
        assert!(store.products.is_empty());
        assert_eq!(store.next_product_id, 1);
    }

    #[test]
    fn duplicate_cart_lines_are_checked_together_before_stock_changes() {
        let mut store = Store::new();
        let result = store.complete_sale(&[(1, 400), (1, 200)], Payment::Card, 0.0, 1);

        assert_eq!(result, Err(ShopError::InsufficientStock));
        assert_eq!(store.products[0].quantity, 500);
        assert_eq!(store.card_income, 0.0);
    }

    #[test]
    fn password_policy_requires_length_case_and_digit() {
        assert!(valid_password("Strong123"));
        assert!(!valid_password("weak1234"));
        assert!(!valid_password("Short1A"));
    }
}
