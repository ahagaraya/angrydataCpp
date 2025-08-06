import os
# os.add_dll_directory(r"C:\msys64\mingw64\bin")  # Добавляет папку с pcre2-8-0.dll

import ctypes

# Загрузка библиотеки
lib = ctypes.cdll.LoadLibrary(r"E:\intellij_idea_projects\cpp\cpp-lib\cpp_lib_final\FOR_WINDOWS\libdetect2_1.dll")    # Нужен полный путь до файла libdetect2_1.dll

# Определение сигнатур функций
lib.cleanText.argtypes = [ctypes.c_char_p]
lib.cleanText.restype = ctypes.c_char_p

lib.detect_emails.argtypes = [ctypes.c_char_p]
lib.detect_emails.restype = ctypes.c_int

lib.detect_cards.argtypes = [ctypes.c_char_p]
lib.detect_cards.restype = ctypes.c_int

lib.detect_phones.argtypes = [ctypes.c_char_p]
lib.detect_phones.restype = ctypes.c_int

lib.detect_snils.argtypes = [ctypes.c_char_p]
lib.detect_snils.restype = ctypes.c_int

lib.detect_inn.argtypes = [ctypes.c_char_p]
lib.detect_inn.restype = ctypes.c_int

lib.detect_ip.argtypes = [ctypes.c_char_p]
lib.detect_ip.restype = ctypes.c_int

lib.detect_ipv6.argtypes = [ctypes.c_char_p]
lib.detect_ipv6.restype = ctypes.c_int

lib.detect_passport.argtypes = [ctypes.c_char_p]
lib.detect_passport.restype = ctypes.c_int

lib.detect_account.argtypes = [ctypes.c_char_p]
lib.detect_account.restype = ctypes.c_int

lib.detect_car_number.argtypes = [ctypes.c_char_p]
lib.detect_car_number.restype = ctypes.c_int


# NEW LINES

lib.detect_oms.argtypes = [ctypes.c_char_p]
lib.detect_oms.restype = ctypes.c_int

lib.detect_address.argtypes = [ctypes.c_char_p]
lib.detect_address.restype = ctypes.c_int

lib.detect_black_list.argtypes = [ctypes.c_char_p]
lib.detect_black_list.restype = ctypes.c_int

lib.detect_valuable_info.argtypes = [ctypes.c_char_p]
lib.detect_valuable_info.restype = ctypes.c_int

lib.detect_login.argtypes = [ctypes.c_char_p]
lib.detect_login.restype = ctypes.c_int

lib.detect_password.argtypes = [ctypes.c_char_p]
lib.detect_password.restype = ctypes.c_int

lib.detect_cvv.argtypes = [ctypes.c_char_p]
lib.detect_cvv.restype = ctypes.c_int

lib.detect_name.argtypes = [ctypes.c_char_p]
lib.detect_name.restype = ctypes.c_int

# Пример входного текста
text = """!"№%:,.;
Email: test@example.com
Card: 5536 9138 0137 9294
5536 9138 0137 9195
Phone: +7 (495) 123-45-67
SNILS: 123-456-789 00
INN: 123456789012
IP: 192.168.0.111
IPv6: 2001:0db8:85a3:0000:0000:8a2e:0370:7334
Passport: 1234 567890
Account: 40817810099910004312


Car number: гос А777АА77
гос. номер авто А123ВС77
"авто: А123 ВС 77"                 
"рег А123ВС199"                    
"номер - А123ВС 177"
абвгдеёжзийклмнопрстуфхцчшщъыьэюя

ОМС: 5054 3507 9100 0964, 5054 3507 9100 0964
5054 3507 9100 0964;
5054 3507 9100 0964

Address: ул. Ленина, д. 1, кв. 2, Москва

BlackList: запрещённое слово

Valuable: безопасность государства
коммерческая тайна к1

Logins: 
useradmin
administrator123
ABCDRFG
for things./

pass: 
P@ssw0rd123
Qwerty123456

cvv:
CVV: 123; 345. 473, 345
CVV: 123, cvv2: 456, CVC 789

Имена: 
1)Иванов Иван Иванович
2) Иванова Мария Сергеевна;
-Усков Святослав Александрович,
Кузьменко Илья Дмитриевич
Илья Дмитриевич Кузьменко.
Кузьменко И. Д.
Кузьменко И.Д.
И. Д. Кузьменко
И.Д. Кузьменко
"""
# with open('test.txt','r') as f:
#     text = f.read()

# Тесты

# cleaned_ptr = lib.clean_text(text.encode('utf-8'))
# cleaned_text = ctypes.string_at(cleaned_ptr).decode('utf-8')
# print("Cleaned text:\t", cleaned_text)
# # Освобождаем память
# lib.free_string(cleaned_ptr)

print(text)

new_text = lib.cleanText(text.encode('utf-8')).decode(encoding='utf-8',errors='ignore')

# print("Cleaned text:\t", lib.cleanText(text.encode('utf-8')).decode(encoding='utf-8',errors='ignore'))
print("Cleaned text:\t", new_text)
print("Email count:\t", lib.detect_emails(new_text.encode('utf-8')))
print("Card count:\t", lib.detect_cards(new_text.encode('utf-8')))
print("Phone count:\t", lib.detect_phones(new_text.encode('utf-8')))
print("SNILS count:\t", lib.detect_snils(new_text.encode('utf-8')))
print("INN count:\t", lib.detect_inn(new_text.encode('utf-8')))
print("IP count:\t", lib.detect_ip(new_text.encode('utf-8')))
print("IPv6 count:\t", lib.detect_ipv6(new_text.encode('utf-8')))
print("Passport count:\t", lib.detect_passport(new_text.encode('utf-8')))
print("Account count:\t", lib.detect_account(new_text.encode('utf-8')))
print("Car number count:", lib.detect_car_number(new_text.encode('utf-8')))


print("OMS count:\t", lib.detect_oms(new_text.encode('utf-8')))
print("Address count:\t", lib.detect_address(new_text.encode('utf-8')))
print("Blacklist count:", lib.detect_black_list(new_text.encode('utf-8')))
print("Valuable count:\t", lib.detect_valuable_info(new_text.encode('utf-8')))
print("Login count:\t", lib.detect_login(new_text.encode('utf-8')))
print("Password count:\t", lib.detect_password(new_text.encode('utf-8')))
print("CVV count:\t", lib.detect_cvv(new_text.encode('utf-8')))
print("Name count:\t", lib.detect_name(new_text.encode('utf-8')))
