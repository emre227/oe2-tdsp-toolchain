%% Quaternion Multiplication

function q_3 = quaternion_mult(q_1, q_2)
    q_3 = zeros(4,1);
    % formel: https://de.mathworks.com/help/aeroblks/quaternionmultiplication.html
    q_3(1) = q_1(1)*q_2(1) - q_1(2)*q_2(2) - q_1(3)*q_2(3) - q_1(4)*q_2(4);
    q_3(2) = q_1(1)*q_2(2) + q_1(2)*q_2(1) + q_1(3)*q_2(4) - q_1(4)*q_2(3);
    q_3(3) = q_1(1)*q_2(3) - q_1(2)*q_2(4) + q_1(3)*q_2(1) + q_1(4)*q_2(2);
    q_3(4) = q_1(1)*q_2(4) + q_1(2)*q_2(3) - q_1(3)*q_2(2) + q_1(4)*q_2(1);
end