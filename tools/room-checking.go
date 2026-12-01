package main

import (
	"encoding/json"
	"errors"
	"fmt"
	"os"
	"strings"
)

func roomWidth(lines []string) (int, error) {
	if len(lines) == 0 {
		return 0, errors.New("Комната пуста")
	}
	width := len(lines[0])
	for i, line := range lines {
		if len(line) != width {
			return 0, fmt.Errorf("строка %d: ожидалась ширина %d, получена %d", i+1, width, len(line))

		}
	}
	return width, nil
}

type Room struct {
	Type string   `json:"type"`
	Grid []string `json:"grid"`
}

func main() {
	if len(os.Args) != 2 {
		fmt.Println("Чтобы программа работала корректно : go run <file_name>")
		return
	}
	file := os.Args[1]
	if !strings.HasSuffix(file, "txt") {
		fmt.Println("Неправильный формат файла, нужен .txt")
		return
	}
	namedata := strings.TrimSuffix(file, ".txt")
	output := namedata + ".json"
	data, err := os.ReadFile(file)
	if err != nil {
		fmt.Println(err, "Ошибка чтения комнаты")
		return
	}

	text := string(data)
	text = strings.ReplaceAll(text, "\r\n", "\n")
	text = strings.TrimSuffix(text, "\n")
	if text == "" {
		fmt.Println("Комната пуста")
		return
	}
	lines := (strings.Split(text, "\n"))
	roomType, ok := strings.CutPrefix(lines[0], "type=")
	if ok == false {
		fmt.Println(err, "Первая строка должна начинаться с =type")
		return
	}
	switch roomType {
	case "normal", "treasure", "shop", "boss":

	default:
		fmt.Println("Неизвестный тип комнаты:", roomType)
		return
	}
	grid := lines[1:]
	width, err := roomWidth(grid)
	if err != nil {
		fmt.Println(err, "Ошибка валидации комнаты")
		return
	}
	if width != 14 || len(grid) != 7 {
		err := fmt.Errorf("ожидалась сетка 14х7, получена %dx%d", width, len(grid))
		fmt.Println(err)
		return
	}
	for i, str := range grid {
		for j, symbols := range str {
			if symbols != 'R' && symbols != 'B' && symbols != '.' {
				err := fmt.Errorf("ожидались символы 'R', 'B', '.', получены в ряду %d колонке %d недопустимые символы %c\n", i+1, j+1, symbols)
				fmt.Println(err)
				return
			}

		}
	}
	room := Room{Type: roomType, Grid: grid} //create room
	encoded, err := json.MarshalIndent(room, "", " ")
	if err != nil {
		fmt.Println("Преобразование не удалось")
		return
	}
	fmt.Println(string(encoded))
	roomjson := os.WriteFile(output, encoded, 0644)
	if roomjson != nil {
		fmt.Println("Ошибка записи файла")
		return
	}

}
