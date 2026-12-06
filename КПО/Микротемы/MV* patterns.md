|Паттерн|Кто обрабатывает ввод|Кто хранит состояние экрана|Чем хорош|Цена|
|---|---|---|---|---|
|MVC|Controller|Model/View, зависит от варианта|Исторически простое разделение.|Много вариантов, термин перегружен.|
|MVP|View + Presenter|Presenter/View|Тестируемость Presenter.|Много ручного кода.|
|MVVM|View + binding commands|ViewModel|Меньше glue-кода при наличии binding.|Нужна поддержка фреймворка.|
|Presentation Model|View + ручное связывание|Presentation Model|Работает без binding-фреймворка.|Binding пишется вручную.|