-- UARMS demo accounts (SHA-256): admin / Admin123!, faculty1 / Faculty123!, student1 / Student123!
-- This seed database is for coursework demonstrations. Change demo passwords before real use.
DROP DATABASE IF EXISTS uarms_db;
CREATE DATABASE uarms_db CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
USE uarms_db;

CREATE TABLE person (
  person_id INT AUTO_INCREMENT PRIMARY KEY, title VARCHAR(20), first_name VARCHAR(60) NOT NULL,
  middle_name VARCHAR(60), last_name VARCHAR(60) NOT NULL, date_of_birth DATE,
  gender VARCHAR(20), nationality VARCHAR(60), email VARCHAR(120) NOT NULL UNIQUE,
  phone VARCHAR(30), street_address VARCHAR(160), digital_address VARCHAR(80), city VARCHAR(60),
  region VARCHAR(60), country VARCHAR(60), emergency_contact_name VARCHAR(120),
  emergency_contact_phone VARCHAR(30), username VARCHAR(60) NOT NULL UNIQUE,
  password_hash CHAR(64) NOT NULL, user_role ENUM('Student','Faculty','Admin') NOT NULL,
  account_status ENUM('Active','Inactive','Suspended') NOT NULL DEFAULT 'Active'
);
CREATE TABLE department (
  department_id INT AUTO_INCREMENT PRIMARY KEY, department_name VARCHAR(100) NOT NULL,
  department_code VARCHAR(20) NOT NULL UNIQUE, head_of_department_id INT NULL,
  office_location VARCHAR(100)
);
CREATE TABLE program (
  program_id INT AUTO_INCREMENT PRIMARY KEY, department_id INT NOT NULL,
  program_name VARCHAR(120) NOT NULL, program_code VARCHAR(20) NOT NULL UNIQUE,
  degree_type VARCHAR(50) NOT NULL, duration_years INT NOT NULL,
  total_credits_required INT NOT NULL,
  CHECK (duration_years > 0), CHECK (total_credits_required > 0),
  FOREIGN KEY (department_id) REFERENCES department(department_id) ON DELETE RESTRICT
);
CREATE TABLE student (
  student_id INT AUTO_INCREMENT PRIMARY KEY, person_id INT NOT NULL UNIQUE,
  program_id INT NOT NULL, admission_date DATE NOT NULL, expected_graduation_year INT NOT NULL,
  academic_level VARCHAR(30), enrollment_status VARCHAR(30) NOT NULL DEFAULT 'Active',
  previous_school VARCHAR(120), entry_qualification VARCHAR(120), guardian_name VARCHAR(120),
  guardian_phone VARCHAR(30), financial_aid_status VARCHAR(30), cgpa DECIMAL(4,2) NOT NULL DEFAULT 0,
  CHECK (cgpa BETWEEN 0 AND 4),
  FOREIGN KEY (person_id) REFERENCES person(person_id) ON DELETE CASCADE,
  FOREIGN KEY (program_id) REFERENCES program(program_id) ON DELETE RESTRICT,
  INDEX ix_student_program (program_id)
);
CREATE TABLE faculty (
  faculty_id INT AUTO_INCREMENT PRIMARY KEY, person_id INT NOT NULL UNIQUE,
  department_id INT NOT NULL, academic_rank VARCHAR(50), specialization VARCHAR(100),
  employment_type VARCHAR(40), employment_date DATE, date_available DATE,
  years_of_experience INT DEFAULT 0, highest_education VARCHAR(80), university_attended VARCHAR(120),
  office_location VARCHAR(100), employment_status VARCHAR(30) NOT NULL DEFAULT 'Active',
  FOREIGN KEY (person_id) REFERENCES person(person_id) ON DELETE CASCADE,
  FOREIGN KEY (department_id) REFERENCES department(department_id) ON DELETE RESTRICT
);
CREATE TABLE admin (
  admin_id INT AUTO_INCREMENT PRIMARY KEY, person_id INT NOT NULL UNIQUE,
  department_id INT NOT NULL, office_or_department VARCHAR(100), role_or_position VARCHAR(80),
  access_level VARCHAR(30), employment_type VARCHAR(40), employment_date DATE,
  employment_status VARCHAR(30) NOT NULL DEFAULT 'Active',
  FOREIGN KEY (person_id) REFERENCES person(person_id) ON DELETE CASCADE,
  FOREIGN KEY (department_id) REFERENCES department(department_id) ON DELETE RESTRICT
);
ALTER TABLE department ADD CONSTRAINT fk_department_head
  FOREIGN KEY (head_of_department_id) REFERENCES faculty(faculty_id) ON DELETE SET NULL;
CREATE TABLE course (
  course_id INT AUTO_INCREMENT PRIMARY KEY, department_id INT NOT NULL,
  course_code VARCHAR(20) NOT NULL UNIQUE, course_title VARCHAR(120) NOT NULL,
  credit_hours INT NOT NULL, description TEXT, academic_level VARCHAR(30), is_active BOOLEAN NOT NULL DEFAULT TRUE,
  CHECK (credit_hours > 0), FOREIGN KEY (department_id) REFERENCES department(department_id) ON DELETE RESTRICT
);
CREATE TABLE program_course (
  program_id INT NOT NULL, course_id INT NOT NULL, course_type VARCHAR(30) NOT NULL,
  recommended_semester INT NOT NULL, PRIMARY KEY (program_id, course_id),
  FOREIGN KEY (program_id) REFERENCES program(program_id) ON DELETE CASCADE,
  FOREIGN KEY (course_id) REFERENCES course(course_id) ON DELETE CASCADE
);
CREATE TABLE semester (
  semester_id INT AUTO_INCREMENT PRIMARY KEY, academic_year VARCHAR(20) NOT NULL,
  semester_name VARCHAR(40) NOT NULL, start_date DATE NOT NULL, end_date DATE NOT NULL,
  registration_deadline DATE NOT NULL, is_current BOOLEAN NOT NULL DEFAULT FALSE,
  UNIQUE (academic_year, semester_name), CHECK (end_date > start_date)
);
CREATE TABLE faculty_course (
  faculty_id INT NOT NULL, course_id INT NOT NULL, semester_id INT NOT NULL,
  PRIMARY KEY (faculty_id, course_id, semester_id),
  FOREIGN KEY (faculty_id) REFERENCES faculty(faculty_id) ON DELETE CASCADE,
  FOREIGN KEY (course_id) REFERENCES course(course_id) ON DELETE RESTRICT,
  FOREIGN KEY (semester_id) REFERENCES semester(semester_id) ON DELETE CASCADE
);
CREATE TABLE enrollment (
  enrollment_id INT AUTO_INCREMENT PRIMARY KEY, student_id INT NOT NULL,
  course_id INT NOT NULL, semester_id INT NOT NULL, enrollment_date DATE NOT NULL,
  enrollment_status ENUM('Enrolled','Completed','Dropped') NOT NULL DEFAULT 'Enrolled',
  UNIQUE (student_id, course_id, semester_id),
  FOREIGN KEY (student_id) REFERENCES student(student_id) ON DELETE CASCADE,
  FOREIGN KEY (course_id) REFERENCES course(course_id) ON DELETE RESTRICT,
  FOREIGN KEY (semester_id) REFERENCES semester(semester_id) ON DELETE RESTRICT,
  INDEX ix_enrollment_student (student_id), INDEX ix_enrollment_course (course_id),
  INDEX ix_enrollment_semester (semester_id)
);
CREATE TABLE grade (
  grade_id INT AUTO_INCREMENT PRIMARY KEY, enrollment_id INT NOT NULL UNIQUE,
  faculty_id INT NOT NULL, continuous_assessment_score DECIMAL(5,2) NOT NULL,
  exam_score DECIMAL(5,2) NOT NULL, total_score DECIMAL(5,2) NOT NULL,
  letter_grade VARCHAR(3) NOT NULL, grade_point DECIMAL(3,2) NOT NULL,
  date_recorded DATE NOT NULL, CHECK (continuous_assessment_score BETWEEN 0 AND 100),
  CHECK (exam_score BETWEEN 0 AND 100), CHECK (total_score BETWEEN 0 AND 100),
  CHECK (grade_point BETWEEN 0 AND 4),
  FOREIGN KEY (enrollment_id) REFERENCES enrollment(enrollment_id) ON DELETE CASCADE,
  FOREIGN KEY (faculty_id) REFERENCES faculty(faculty_id) ON DELETE RESTRICT
);
CREATE TABLE fee (
  fee_id INT AUTO_INCREMENT PRIMARY KEY, student_id INT NOT NULL, semester_id INT NOT NULL,
  fee_type VARCHAR(60) NOT NULL, amount_due DECIMAL(10,2) NOT NULL,
  amount_paid DECIMAL(10,2) NOT NULL DEFAULT 0, due_date DATE NOT NULL,
  payment_status ENUM('Unpaid','Partially Paid','Paid') NOT NULL DEFAULT 'Unpaid',
  CHECK (amount_due >= 0), CHECK (amount_paid >= 0 AND amount_paid <= amount_due),
  FOREIGN KEY (student_id) REFERENCES student(student_id) ON DELETE CASCADE,
  FOREIGN KEY (semester_id) REFERENCES semester(semester_id) ON DELETE RESTRICT,
  INDEX ix_fee_student (student_id)
);
CREATE TABLE payment (
  payment_id INT AUTO_INCREMENT PRIMARY KEY, fee_id INT NOT NULL, admin_id INT NOT NULL,
  amount DECIMAL(10,2) NOT NULL, payment_date DATE NOT NULL,
  payment_method VARCHAR(40) NOT NULL, receipt_number VARCHAR(50) NOT NULL UNIQUE,
  CHECK (amount > 0), FOREIGN KEY (fee_id) REFERENCES fee(fee_id) ON DELETE CASCADE,
  FOREIGN KEY (admin_id) REFERENCES admin(admin_id) ON DELETE RESTRICT
);

INSERT INTO department (department_id,department_name,department_code,office_location) VALUES
(1,'Computer Science','CS','Block A'),(2,'Business','BUS','Block B'),(3,'Engineering','ENG','Block C');
-- The demo programs use six credits so the small seed can demonstrate graduation classes.
INSERT INTO program VALUES
(1,1,'BSc Computer Science','BCS','Bachelor',4,6),
(2,1,'BSc Information Technology','BIT','Bachelor',4,6),
(3,2,'BSc Accounting','BAC','Bachelor',4,6),
(4,3,'BSc Electrical Engineering','BEE','Bachelor',4,6);
INSERT INTO course VALUES
(1,1,'CS101','Programming I',3,'Introduction to programming','100',TRUE),
(2,1,'CS102','Data Structures',3,'Core data structures','100',TRUE),
(3,1,'CS201','Database Systems',3,'Relational databases','200',TRUE),
(4,1,'CS202','Computer Networks',3,'Network fundamentals','200',TRUE),
(5,1,'IT101','Digital Systems',3,'IT foundations','100',TRUE),
(6,2,'BUS101','Accounting Principles',3,'Accounting foundations','100',TRUE),
(7,2,'BUS201','Business Finance',3,'Finance concepts','200',TRUE),
(8,3,'ENG101','Engineering Mathematics',3,'Engineering math','100',TRUE),
(9,3,'ENG201','Circuit Analysis',3,'Electrical circuits','200',TRUE),
(10,1,'CS301','Software Engineering',3,'Software process','300',TRUE);
INSERT INTO program_course VALUES
(1,1,'Core',1),(1,2,'Core',2),(1,3,'Core',3),(1,4,'Elective',4),(1,10,'Core',5),
(2,1,'Core',1),(2,3,'Core',3),(2,5,'Core',2),(3,6,'Core',1),(3,7,'Core',3),(4,8,'Core',1),(4,9,'Core',3);
INSERT INTO semester VALUES
(1,'2025/2026','First Semester','2025-09-01','2025-12-20','2025-09-20',FALSE),
(2,'2026/2027','First Semester','2026-09-01','2026-12-20','2026-12-15',TRUE);
INSERT INTO person (person_id,first_name,last_name,email,username,password_hash,user_role) VALUES
(1,'System','Administrator','admin@uarms.edu','admin','3eb3fe66b31e3b4d10fa70b5cad49c7112294af6ae4e476a1c405155d45aa121','Admin'),
(2,'Ama','Mensah','ama@uarms.edu','faculty1','61134d6ccb23f8ac7c2a0f7fcbc1fab0291353e7836c28b83c7ff079a7c91de3','Faculty'),
(3,'Kojo','Owusu','kojo@uarms.edu','faculty2','61134d6ccb23f8ac7c2a0f7fcbc1fab0291353e7836c28b83c7ff079a7c91de3','Faculty'),
(4,'Esi','Boateng','esi@uarms.edu','faculty3','61134d6ccb23f8ac7c2a0f7fcbc1fab0291353e7836c28b83c7ff079a7c91de3','Faculty'),
(5,'Kofi','Asare','kofi@uarms.edu','student1','cb2433073edb25ca77f0445dcdbd7e7c568196eef1cd54da7228ddd227240e2e','Student'),
(6,'Abena','Amoah','abena@uarms.edu','student2','cb2433073edb25ca77f0445dcdbd7e7c568196eef1cd54da7228ddd227240e2e','Student'),
(7,'Yaw','Adjei','yaw@uarms.edu','student3','cb2433073edb25ca77f0445dcdbd7e7c568196eef1cd54da7228ddd227240e2e','Student'),
(8,'Akosua','Frimpong','akosua@uarms.edu','student4','cb2433073edb25ca77f0445dcdbd7e7c568196eef1cd54da7228ddd227240e2e','Student'),
(9,'Kwame','Darko','kwame@uarms.edu','student5','cb2433073edb25ca77f0445dcdbd7e7c568196eef1cd54da7228ddd227240e2e','Student'),
(10,'Adwoa','Osei','adwoa@uarms.edu','student6','cb2433073edb25ca77f0445dcdbd7e7c568196eef1cd54da7228ddd227240e2e','Student'),
(11,'Nana','Tetteh','nana@uarms.edu','student7','cb2433073edb25ca77f0445dcdbd7e7c568196eef1cd54da7228ddd227240e2e','Student'),
(12,'Efua','Sarpong','efua@uarms.edu','student8','cb2433073edb25ca77f0445dcdbd7e7c568196eef1cd54da7228ddd227240e2e','Student');
INSERT INTO faculty VALUES
(1,2,1,'Senior Lecturer','Software','Full-time','2019-09-01','2019-09-01',8,'MSc','UG','A101','Active'),
(2,3,2,'Lecturer','Accounting','Full-time','2020-09-01','2020-09-01',6,'MSc','KNUST','B102','Active'),
(3,4,3,'Lecturer','Electrical','Full-time','2021-09-01','2021-09-01',5,'MSc','KNUST','C103','Active');
INSERT INTO admin VALUES (1,1,1,'Registry','System Administrator','Full','Full-time','2020-01-01','Active');
UPDATE department SET head_of_department_id=1 WHERE department_id=1;
INSERT INTO student VALUES
(1,5,1,'2022-09-01',2026,'400','Active','Central High','WASSCE','Ama Asare','020000001','None',3.80),
(2,6,1,'2022-09-01',2026,'400','Active','North High','WASSCE','Kofi Amoah','020000002','None',3.20),
(3,7,2,'2022-09-01',2026,'400','Active','West High','WASSCE','Esi Adjei','020000003','None',2.70),
(4,8,3,'2022-09-01',2026,'400','Active','East High','WASSCE','Yaw Frimpong','020000004','None',2.20),
(5,9,4,'2022-09-01',2026,'400','Active','South High','WASSCE','Akua Darko','020000005','None',1.80),
(6,10,1,'2024-09-01',2028,'200','Active','Central High','WASSCE','Kojo Osei','020000006','Partial',3.10),
(7,11,2,'2024-09-01',2028,'200','Active','North High','WASSCE','Ama Tetteh','020000007','None',2.90),
(8,12,4,'2024-09-01',2028,'200','Active','East High','WASSCE','Kofi Sarpong','020000008','None',2.50);
INSERT INTO faculty_course VALUES (1,1,1),(1,2,1),(1,3,1),(2,6,1),(2,7,1),(3,8,1),(3,9,1);
INSERT INTO enrollment VALUES
(1,1,1,1,'2025-09-05','Completed'),(2,1,2,1,'2025-09-05','Completed'),
(3,2,1,1,'2025-09-05','Completed'),(4,2,2,1,'2025-09-05','Completed'),
(5,3,1,1,'2025-09-05','Completed'),(6,3,5,1,'2025-09-05','Completed'),
(7,4,6,1,'2025-09-05','Completed'),(8,4,7,1,'2025-09-05','Completed'),
(9,5,8,1,'2025-09-05','Completed'),(10,5,9,1,'2025-09-05','Completed'),
(11,6,1,2,'2026-09-05','Enrolled'),(12,7,1,2,'2026-09-05','Enrolled'),(13,8,8,2,'2026-09-05','Enrolled');
INSERT INTO grade VALUES
(1,1,1,38,52,90,'A',4.0,'2025-12-18'),(2,2,1,37,51,88,'A',4.0,'2025-12-18'),
(3,3,1,32,48,80,'A',4.0,'2025-12-18'),(4,4,1,30,44,74,'B',3.0,'2025-12-18'),
(5,5,1,27,43,70,'B',3.0,'2025-12-18'),(6,6,1,25,40,65,'C+',2.5,'2025-12-18'),
(7,7,2,20,40,60,'C',2.0,'2025-12-18'),(8,8,2,22,38,60,'C',2.0,'2025-12-18'),
(9,9,3,20,30,50,'D',1.0,'2025-12-18'),(10,10,3,20,30,50,'D',1.0,'2025-12-18');
INSERT INTO fee VALUES
(1,1,1,'Tuition',5000,5000,'2025-10-01','Paid'),(2,2,1,'Tuition',5000,3000,'2025-10-01','Partially Paid'),
(3,3,1,'Tuition',5000,0,'2025-10-01','Unpaid'),(4,4,1,'Tuition',5000,2500,'2025-10-01','Partially Paid'),
(5,5,1,'Tuition',5000,0,'2025-10-01','Unpaid'),(6,6,2,'Tuition',5200,1000,'2026-10-01','Partially Paid'),
(7,7,2,'Tuition',5200,0,'2026-10-01','Unpaid'),(8,8,2,'Tuition',5200,0,'2026-10-01','Unpaid');
INSERT INTO payment VALUES
(1,1,1,5000,'2025-09-10','Mobile Money','RCPT-001'),(2,2,1,3000,'2025-09-11','Bank','RCPT-002'),
(3,4,1,2500,'2025-09-12','Cash','RCPT-003'),(4,6,1,1000,'2026-09-12','Mobile Money','RCPT-004');
