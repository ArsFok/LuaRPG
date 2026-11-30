return {
    name = "Дракон",
    health = 100,

    attack = function(player_hp)
        if player_hp < 40 then
            print("Dragon breathes a powerful flame!")
            return 28
        end

        print("Dragon attacks with fire breath.")
        return 20
    end
}
