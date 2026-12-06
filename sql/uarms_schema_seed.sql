CREATE DATABASE IF NOT EXISTS uarms_db;
USE uarms_db;

SET FOREIGN_KEY_CHECKS = 0;
DROP TABLE IF EXISTS payment;
DROP TABLE IF EXISTS fee;
DROP TABLE IF EXISTS grade;
DROP TABLE IF EXISTS enrollment;
DROP TABLE IF EXISTS faculty_course;
DROP TABLE IF EXISTS program_course;
DROP TABLE IF EXISTS course;
DROP TABLE IF EXISTS semester;
DROP TABLE IF EXISTS student;
DROP TABLE IF EXISTS admin;
DROP TABLE IF EXISTS faculty;
DROP TABLE IF EXISTS program;
DROP TABLE IF EXISTS department;
DROP TABLE IF EXISTS person;
SET FOREIGN_KEY_CHECKS = 1;

-- 1. person (11 columns)
CREATE TABLE person (
    person_id INT AUTO_INCREMENT PRIMARY KEY,
    first_name VARCHAR(50) NOT NULL,
    last_name VARCHAR(50) NOT NULL,
    date_of_birth DATE,
    gender VARCHAR(20),
    nationality VARCHAR(50),
    email VARCHAR(100) NOT NULL UNIQUE,
    phone VARCHAR(30),
    password_hash VARCHAR(255) NOT NULL,
    user_role ENUM('Admin', 'Registry', 'Finance', 'Faculty', 'Student') NOT NULL,
    account_status ENUM('Active', 'Inactive', 'Suspended') NOT NULL DEFAULT 'Active'
);

-- 2. department (head_of_department_id FK added via ALTER TABLE after faculty)
CREATE TABLE department (
    department_id INT AUTO_INCREMENT PRIMARY KEY,
    department_name VARCHAR(100) NOT NULL UNIQUE,
    department_code VARCHAR(20) NOT NULL UNIQUE,
    head_of_department_id INT NULL,
    office_location VARCHAR(100)
);

-- 3. program
CREATE TABLE program (
    program_id INT AUTO_INCREMENT PRIMARY KEY,
    department_id INT NOT NULL,
    program_name VARCHAR(100) NOT NULL,
    program_code VARCHAR(20) NOT NULL UNIQUE,
    degree_type VARCHAR(50) NOT NULL,
    duration_years INT NOT NULL DEFAULT 4,
    total_credits_required INT NOT NULL DEFAULT 120,
    FOREIGN KEY (department_id) REFERENCES department(department_id)
        ON DELETE RESTRICT ON UPDATE CASCADE
);

-- 4. faculty (8 columns)
CREATE TABLE faculty (
    faculty_id INT AUTO_INCREMENT PRIMARY KEY,
    person_id INT NOT NULL UNIQUE,
    department_id INT NOT NULL,
    academic_rank VARCHAR(50),
    specialization VARCHAR(100),
    employment_date DATE,
    office_location VARCHAR(100),
    employment_status VARCHAR(30) NOT NULL DEFAULT 'Active',
    FOREIGN KEY (person_id) REFERENCES person(person_id)
        ON DELETE CASCADE ON UPDATE CASCADE,
    FOREIGN KEY (department_id) REFERENCES department(department_id)
        ON DELETE RESTRICT ON UPDATE CASCADE
);

ALTER TABLE department
    ADD CONSTRAINT fk_department_hod
    FOREIGN KEY (head_of_department_id) REFERENCES faculty(faculty_id)
    ON DELETE SET NULL ON UPDATE CASCADE;

-- 5. admin (6 columns; covers Admin, Registry, and Finance staff)
CREATE TABLE admin (
    admin_id INT AUTO_INCREMENT PRIMARY KEY,
    person_id INT NOT NULL UNIQUE,
    department_id INT NULL,
    role_or_position VARCHAR(80) NOT NULL,
    access_level VARCHAR(40) NOT NULL,
    employment_status VARCHAR(30) NOT NULL DEFAULT 'Active',
    FOREIGN KEY (person_id) REFERENCES person(person_id)
        ON DELETE CASCADE ON UPDATE CASCADE,
    FOREIGN KEY (department_id) REFERENCES department(department_id)
        ON DELETE SET NULL ON UPDATE CASCADE
);

-- 6. student (8 columns)
CREATE TABLE student (
    student_id INT AUTO_INCREMENT PRIMARY KEY,
    person_id INT NOT NULL UNIQUE,
    program_id INT NOT NULL,
    admission_date DATE NOT NULL,
    expected_graduation_year INT NOT NULL,
    academic_level VARCHAR(20) NOT NULL DEFAULT '100',
    enrollment_status VARCHAR(30) NOT NULL DEFAULT 'Active',
    cgpa DECIMAL(3,2) NOT NULL DEFAULT 0.00,
    FOREIGN KEY (person_id) REFERENCES person(person_id)
        ON DELETE CASCADE ON UPDATE CASCADE,
    FOREIGN KEY (program_id) REFERENCES program(program_id)
        ON DELETE RESTRICT ON UPDATE CASCADE
);

-- 7. semester
CREATE TABLE semester (
    semester_id INT AUTO_INCREMENT PRIMARY KEY,
    academic_year VARCHAR(15) NOT NULL,
    semester_name VARCHAR(30) NOT NULL,
    start_date DATE NOT NULL,
    end_date DATE NOT NULL,
    registration_deadline DATE NOT NULL,
    is_current BOOLEAN NOT NULL DEFAULT FALSE
);

-- 8. course
CREATE TABLE course (
    course_id INT AUTO_INCREMENT PRIMARY KEY,
    department_id INT NOT NULL,
    course_code VARCHAR(20) NOT NULL UNIQUE,
    course_title VARCHAR(100) NOT NULL,
    credit_hours INT NOT NULL DEFAULT 3,
    description TEXT,
    academic_level VARCHAR(20),
    is_active BOOLEAN NOT NULL DEFAULT TRUE,
    FOREIGN KEY (department_id) REFERENCES department(department_id)
        ON DELETE RESTRICT ON UPDATE CASCADE
);

-- 9. faculty_course
CREATE TABLE faculty_course (
    faculty_id INT NOT NULL,
    course_id INT NOT NULL,
    semester_id INT NOT NULL,
    PRIMARY KEY (faculty_id, course_id, semester_id),
    FOREIGN KEY (faculty_id) REFERENCES faculty(faculty_id)
        ON DELETE CASCADE ON UPDATE CASCADE,
    FOREIGN KEY (course_id) REFERENCES course(course_id)
        ON DELETE RESTRICT ON UPDATE CASCADE,
    FOREIGN KEY (semester_id) REFERENCES semester(semester_id)
        ON DELETE RESTRICT ON UPDATE CASCADE
);

-- 10. enrollment
CREATE TABLE enrollment (
    enrollment_id INT AUTO_INCREMENT PRIMARY KEY,
    student_id INT NOT NULL,
    course_id INT NOT NULL,
    semester_id INT NOT NULL,
    enrollment_date DATE NOT NULL,
    enrollment_status VARCHAR(30) NOT NULL DEFAULT 'Enrolled',
    UNIQUE KEY uq_enrollment (student_id, course_id, semester_id),
    INDEX idx_enrollment_student (student_id),
    INDEX idx_enrollment_course (course_id),
    INDEX idx_enrollment_semester (semester_id),
    FOREIGN KEY (student_id) REFERENCES student(student_id)
        ON DELETE CASCADE ON UPDATE CASCADE,
    FOREIGN KEY (course_id) REFERENCES course(course_id)
        ON DELETE RESTRICT ON UPDATE CASCADE,
    FOREIGN KEY (semester_id) REFERENCES semester(semester_id)
        ON DELETE RESTRICT ON UPDATE CASCADE
);

-- 11. grade
CREATE TABLE grade (
    grade_id INT AUTO_INCREMENT PRIMARY KEY,
    enrollment_id INT NOT NULL UNIQUE,
    faculty_id INT NOT NULL,
    continuous_assessment_score DECIMAL(5,2) DEFAULT 0.00,
    exam_score DECIMAL(5,2) DEFAULT 0.00,
    total_score DECIMAL(5,2) DEFAULT 0.00,
    letter_grade VARCHAR(5),
    grade_point DECIMAL(3,2),
    date_recorded DATE,
    FOREIGN KEY (enrollment_id) REFERENCES enrollment(enrollment_id)
        ON DELETE CASCADE ON UPDATE CASCADE,
    FOREIGN KEY (faculty_id) REFERENCES faculty(faculty_id)
        ON DELETE RESTRICT ON UPDATE CASCADE
);

-- 12. fee
CREATE TABLE fee (
    fee_id INT AUTO_INCREMENT PRIMARY KEY,
    student_id INT NOT NULL,
    semester_id INT NOT NULL,
    fee_type VARCHAR(50) NOT NULL,
    amount_due DECIMAL(10,2) NOT NULL,
    amount_paid DECIMAL(10,2) NOT NULL DEFAULT 0.00,
    due_date DATE NOT NULL,
    payment_status VARCHAR(30) NOT NULL DEFAULT 'Unpaid',
    FOREIGN KEY (student_id) REFERENCES student(student_id)
        ON DELETE CASCADE ON UPDATE CASCADE,
    FOREIGN KEY (semester_id) REFERENCES semester(semester_id)
        ON DELETE RESTRICT ON UPDATE CASCADE
);

-- 13. payment
CREATE TABLE payment (
    payment_id INT AUTO_INCREMENT PRIMARY KEY,
    fee_id INT NOT NULL,
    admin_id INT NOT NULL,
    amount DECIMAL(10,2) NOT NULL,
    payment_date DATE NOT NULL,
    payment_method VARCHAR(40) NOT NULL,
    receipt_number VARCHAR(50) NOT NULL UNIQUE,
    FOREIGN KEY (fee_id) REFERENCES fee(fee_id)
        ON DELETE CASCADE ON UPDATE CASCADE,
    FOREIGN KEY (admin_id) REFERENCES admin(admin_id)
        ON DELETE RESTRICT ON UPDATE CASCADE
);

-- ==========================================
-- SEED DATA
-- ==========================================

INSERT INTO department (department_name, department_code, office_location) VALUES
('Computer Science & Information Systems', 'CSIS', 'FabLab Block B'),
('Business Administration', 'BA', 'Jackson Hall'),
('University Administration', 'ADMIN', 'Administration Block');

INSERT INTO program (department_id, program_name, program_code, degree_type, duration_years, total_credits_required) VALUES
(1, 'BSc Computer Science', 'BSCS', 'BSc', 4, 128),
(1, 'BSc Management Information Systems', 'BSMIS', 'BSc', 4, 128),
(2, 'BSc Business Administration', 'BSBA', 'BSc', 4, 128);

-- Starter logins (use email + password; salted SHA-256 hashes formatted as <salt>:<sha256(salt + password)>)
INSERT INTO person (first_name, last_name, date_of_birth, gender, nationality, email, phone, password_hash, user_role, account_status) VALUES
('System', 'Admin', '1990-01-15', 'Male', 'Ghanaian', 'admin@uarms.edu', '+233200000001', CONCAT('1a2b3c4d5e6f708192a3b4c5d6e7f809:', SHA2(CONCAT('1a2b3c4d5e6f708192a3b4c5d6e7f809', 'admin123'), 256)), 'Admin', 'Active'),
('Abena', 'Osei', '1992-05-12', 'Female', 'Ghanaian', 'registry@uarms.edu', '+233200000002', CONCAT('2b3c4d5e6f708192a3b4c5d6e7f8091a:', SHA2(CONCAT('2b3c4d5e6f708192a3b4c5d6e7f8091a', 'registry123'), 256)), 'Registry', 'Active'),
('Kofi', 'Appiah', '1989-08-20', 'Male', 'Ghanaian', 'finance@uarms.edu', '+233200000003', CONCAT('3c4d5e6f708192a3b4c5d6e7f8091a2b:', SHA2(CONCAT('3c4d5e6f708192a3b4c5d6e7f8091a2b', 'finance123'), 256)), 'Finance', 'Active'),
('Kwame', 'Mensah', '1984-03-10', 'Male', 'Ghanaian', 'faculty@uarms.edu', '+233200000004', CONCAT('4d5e6f708192a3b4c5d6e7f8091a2b3c:', SHA2(CONCAT('4d5e6f708192a3b4c5d6e7f8091a2b3c', 'faculty123'), 256)), 'Faculty', 'Active'),
('Ama', 'Boateng', '2004-11-05', 'Female', 'Ghanaian', 'student@uarms.edu', '+233200000005', CONCAT('5e6f708192a3b4c5d6e7f8091a2b3c4d:', SHA2(CONCAT('5e6f708192a3b4c5d6e7f8091a2b3c4d', 'student123'), 256)), 'Student', 'Active');

INSERT INTO admin (person_id, department_id, role_or_position, access_level, employment_status) VALUES
(1, 3, 'System Administrator', 'Full', 'Active'),
(2, 3, 'Registry Officer', 'Registry', 'Active'),
(3, 3, 'Student Accounts Officer', 'Finance', 'Active');

INSERT INTO faculty (person_id, department_id, academic_rank, specialization, employment_date, office_location, employment_status) VALUES
(4, 1, 'Senior Lecturer', 'Software Engineering', '2020-09-01', 'CSIS-204', 'Active');

UPDATE department SET head_of_department_id = 1 WHERE department_id = 1;

INSERT INTO student (person_id, program_id, admission_date, expected_graduation_year, academic_level, enrollment_status, cgpa) VALUES
(5, 1, '2024-09-01', 2028, '300', 'Active', 3.75);

INSERT INTO semester (academic_year, semester_name, start_date, end_date, registration_deadline, is_current) VALUES
('2026/2027', 'Fall', '2026-09-01', '2026-12-18', '2026-09-20', TRUE);

INSERT INTO course (department_id, course_code, course_title, credit_hours, description, academic_level, is_active) VALUES
(1, 'CS313', 'Intermediate Computer Programming', 3, 'Object-oriented programming in C++', '300', TRUE),
(1, 'CS323', 'Database Systems', 3, 'Relational database design and SQL', '300', TRUE);

INSERT INTO faculty_course (faculty_id, course_id, semester_id) VALUES
(1, 1, 1),
(1, 2, 1);

INSERT INTO enrollment (student_id, course_id, semester_id, enrollment_date, enrollment_status) VALUES
(1, 1, 1, '2026-09-05', 'Enrolled'),
(1, 2, 1, '2026-09-05', 'Enrolled');

INSERT INTO grade (enrollment_id, faculty_id, continuous_assessment_score, exam_score, total_score, letter_grade, grade_point, date_recorded) VALUES
(1, 1, 34.00, 51.50, 85.50, 'A', 4.00, '2026-12-01');

INSERT INTO fee (student_id, semester_id, fee_type, amount_due, amount_paid, due_date, payment_status) VALUES
(1, 1, 'Tuition', 4500.00, 2500.00, '2026-10-15', 'Partial');

INSERT INTO payment (fee_id, admin_id, amount, payment_date, payment_method, receipt_number) VALUES
(1, 3, 2500.00, '2026-09-10', 'Bank Transfer', 'RCPT-2026-0001');

-- ==========================================
-- LEAST-PRIVILEGE APPLICATION USER
-- ==========================================

DROP USER IF EXISTS 'uarms_app'@'localhost';
DROP USER IF EXISTS 'uarms_app'@'127.0.0.1';

CREATE USER 'uarms_app'@'localhost' IDENTIFIED BY 'UarmsApp_2026!';
CREATE USER 'uarms_app'@'127.0.0.1' IDENTIFIED BY 'UarmsApp_2026!';

GRANT SELECT, INSERT, UPDATE, DELETE ON uarms_db.* TO 'uarms_app'@'localhost';
GRANT SELECT, INSERT, UPDATE, DELETE ON uarms_db.* TO 'uarms_app'@'127.0.0.1';

FLUSH PRIVILEGES;